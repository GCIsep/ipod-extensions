/* SPDX-License-Identifier: GPL-3.0-only
 * Search Covers: Music > Search shows covers. Apple's search only ever draws an icon for each kind of result
 * (artist, album, song, podcast...), also on an iPod synced by iTunes.
 *
 * How: the search results object is asked for "resource <property> of row <n>". For the row's picture (property
 * 0x7697, a 55x55 bitmap) we answer with the cover, loaded by Apple's own ArtworkThumb_Load in the 55x55 format the
 * song lists use, so RevisionOS's cover memory and Folder Sync's covers work here too. Everything else, and every
 * row without a cover, goes to Apple's function.
 *   A row is {handle, kind}: kind 0 artist, 1 album (a place in the browser's album table, whose entries carry a
 * cover number), 2 song or video (a place in the browser's song table). Read the way Apple's row title code does. */

#include "osos-2.0.5.h"
#include "rv_api.h"
#include "rv_libc.h"
#include "rv_sites.h"
#include "rv_ui.h"

#define APPLE_ROW_RESOURCE 0x08128a90u          /* the function in the slot we replace */
#define TYPE_BITMAP 0x424d6170u                 /* 'BMap' */
#define PROPERTY_ROW_PICTURE 0x7697u
#define SEARCH_BROWSER 0x28u                    /* results: handle -> LibraryBrowser */
#define SEARCH_ROWS 0x58u                       /* results: rows begin, end */
#define BROWSER_SONGS 0xeecu                    /* MediaBrowser: table of MediaEntry pointers, count at +8 */
#define BROWSER_SONG_COUNT 0xef4u
#define OWNER_ARTWORK 0xf9cu                    /* the owner's ArtworkDatabase */
#define ENTRY_IS_GROUP 0x1du                    /* bit 0: not a song */
#define COVER_FORMAT 1061                       /* 55x55, rows of 56 pixels */
#define COVER_BYTES 6160u
#define THUMB_SLACK 44u                         /* header and alignment, as ArtworkThumb_Load allocates */
#define SLOTS 12u                               /* about three screens of rows */

enum { ROW_ARTIST, ROW_ALBUM, ROW_SONG };
struct row {
    int32_t handle;
    uint8_t kind;
};

struct cover {
    uint32_t id;            /* the picture's number in the ArtworkDB; 0: free */
    uint32_t used;
    uint8_t *buffer;        /* kept once made: a view may still hold the bitmap */
    void *bitmap;           /* NULL: this picture couldn't be loaded */
};

typedef int (*row_resource)(void *results, uint32_t type, uint32_t property, int32_t index, void **out);

static const struct rv_api *api;
static rv_extension_handle self;
static struct cover covers[SLOTS];
static uint32_t clock_;

static int disk_mode(void)
{
    return App && (RV_FIELD(App, App_in_disk_mode, uint8_t) || RV_FIELD(App, App_disk_mode_requested, uint8_t));
}

/* The row's MediaBrowser, or NULL. */
static void *browser_of(void *results)
{
    void **handle = RV_FIELD(results, SEARCH_BROWSER, void **);
    void *library = handle ? *handle : NULL;
    return library ? RV_FIELD(library, LibraryBrowser_browser, void *) : NULL;
}

/* The number of the row's cover in the ArtworkDB, 0 for none. */
static uint32_t cover_id(void *browser, const struct row *row)
{
    if (row->handle < 0)
        return 0;
    uint32_t at = (uint32_t)row->handle;
    if (row->kind == ROW_ALBUM) {
        const uint8_t *first = RV_FIELD(browser, MediaBrowser_albums, const uint8_t *);
        const uint8_t *end = RV_FIELD(browser, MediaBrowser_albums_end, const uint8_t *);
        if (!first || at >= (uint32_t)(end - first) / AlbumGroup_bytes)
            return 0;
        return RV_FIELD(first + at * AlbumGroup_bytes, AlbumGroup_artwork, uint32_t);
    }
    if (row->kind == ROW_SONG) {
        void **songs = RV_FIELD(browser, BROWSER_SONGS, void **);
        if (!songs || at >= RV_FIELD(browser, BROWSER_SONG_COUNT, uint32_t))
            return 0;
        void *entry = songs[at];
        if (!entry || RV_FIELD(entry, ENTRY_IS_GROUP, uint8_t) & 1)
            return 0;
        void *record = RV_FIELD(entry, MediaEntry_song_record, void *);
        return record ? MediaBrowser_GetRecordArtworkId(MediaBrowser_GetOwner(browser), record) : 0;
    }
    return 0;
}

static void *load(struct cover *cover, void *database)
{
    void *image = ArtworkDatabase_FindById(database, cover->id);
    uint8_t *thumb = image ? ArtworkThumb_Iter(image, NULL, COVER_FORMAT) : NULL;
    if (!thumb || RV_FIELD(thumb, ArtworkThumb_size, uint32_t) > COVER_BYTES)
        return NULL;
    if (!cover->buffer)
        cover->buffer = api->alloc(self, COVER_BYTES + THUMB_SLACK);
    if (!cover->buffer)
        return NULL;
    uint32_t view[8];                           /* an ArtworkThumbView with its memory already given */
    memset(view, 0, sizeof view);
    RV_FIELD(view, ArtworkThumbView_raw_buf, void *) = cover->buffer;
    RV_FIELD(view, ArtworkThumbView_thumb, void *) = thumb;
    RV_FIELD(view, ArtworkThumbView_format, int16_t) = COVER_FORMAT;
    ArtworkThumb_Load(view, NULL);
    return RV_FIELD(view, ArtworkThumbView_bmap, void *);
}

static void *cover_bitmap(void *database, uint32_t id)
{
    struct cover *oldest = &covers[0];
    clock_++;
    for (uint32_t i = 0; i < SLOTS; i++) {
        if (covers[i].id == id) {
            covers[i].used = clock_;
            return covers[i].bitmap;
        }
        if (covers[i].used < oldest->used)
            oldest = &covers[i];
    }
    oldest->id = id;
    oldest->used = clock_;
    oldest->bitmap = NULL;
    oldest->bitmap = load(oldest, database);
    return oldest->bitmap;
}

static int on_row_resource(void *results, uint32_t type, uint32_t property, int32_t index, void **out)
{
    if (type == TYPE_BITMAP && property == PROPERTY_ROW_PICTURE && index >= 0 && out && !disk_mode()) {
        const struct row *rows = RV_FIELD(results, SEARCH_ROWS, const struct row *);
        const struct row *end = RV_FIELD(results, SEARCH_ROWS + 4, const struct row *);
        void *browser = browser_of(results);
        if (rows && browser && index < end - rows) {
            uint32_t id = cover_id(browser, &rows[index]);
            void *owner = id ? MediaBrowser_GetOwner(browser) : NULL;
            void *database = owner ? RV_FIELD(owner, OWNER_ARTWORK, void *) : NULL;
            void *bitmap = database ? cover_bitmap(database, id) : NULL;
            if (bitmap) {
                *out = bitmap;
                return 1;
            }
        }
    }
    return ((row_resource)APPLE_ROW_RESOURCE)(results, type, property, index, out);
}

/* A sync gives the pictures new numbers: what we hold is another song's cover then. */
static uint32_t on_disk_mode_exit(const void *next)
{
    for (uint32_t i = 0; i < SLOTS; i++) {
        covers[i].id = 0;
        covers[i].used = 0;
        covers[i].bitmap = NULL;
    }
    return api->hook_next(next, 0, 0, 0, 0, 0, 0);
}

static const struct rv_hook hooks[] = {
    RV_HOOK_POINTER(RV_RAW_SITE(0), on_row_resource),
    RV_HOOK_FILTER(RV_SITE_DiskModeExit_PopToMainScreen_call, on_disk_mode_exit),
};

static const struct rv_descriptor extension = {
    .size = sizeof extension,
    RV_HOOKS(hooks),
};

const struct rv_descriptor *rv_module_entry(const struct rv_api *core, rv_extension_handle handle)
{
    api = core;
    self = handle;
    return &extension;
}
