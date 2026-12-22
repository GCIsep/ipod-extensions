/* SPDX-License-Identifier: GPL-3.0-only
 * Now Playing Cover: the main menu's Now Playing row shows the playing song's cover.
 *
 * Apple's pane for that row (layout MainMenus_Main_Screen_NoNowPlayingArt, used by nothing else) has the song's
 * title, artist and album under a 119x119 picture, but the picture is always the "no music" note.
 *
 * How: the pane names its picture by a resource number. We point that entry at a bitmap of our own, of the same
 * size, and paint into it. The view keeps the address of the pixels, so the bitmap is made once, never moved and
 * never freed; a new song only needs new pixels and a redraw.
 * When to paint: after each message the UI has handled, if this pane is up and the playing song isn't the one
 * painted. That covers highlighting the row, coming back to the menu and the song changing. */

#include "osos-2.0.5.h"
#include "rv_api.h"
#include "rv_libc.h"
#include "rv_media.h"
#include "rv_sites.h"
#include "rv_ui.h"

#define PANE_LAYOUT 0x0dad07a7u                 /* MainMenus_Main_Screen_NoNowPlayingArt */
#define PANE_PICTURE_SOURCE 0x3b1u              /* 'SORC': where the pane's picture comes from */
#define NOTE_PICTURE 0x0dad0136u                /* No_Content_Music_Preview_Image, 119x119 coverage */
#define NOTE_COLOR 0x0dad00d1u                  /* 'COLR' the pane draws the note in */
#define OUR_PICTURE 0x0dadfc01u                 /* past Apple's numbers (0x0dad0122..0x0dad0e35) */
#define RESOURCE_COLOR 0x434f4c52u              /* 'COLR' */
#define OWNER_ARTWORK 0xf9cu                    /* the browser owner's ArtworkDatabase */

#define SIDE 119u
#define PICTURE_BYTES (BMap_payload + SIDE * SIDE * 4u)
#define COVER_MAX 320u
#define COVER_BYTES (COVER_MAX * COVER_MAX * 2u)
#define THUMB_SLACK 44u                         /* header and alignment, as ArtworkThumb_Load allocates */

static const struct rv_api *api;
static rv_extension_handle self;
static uint8_t *picture;                        /* our bitmap in Apple's resource bank */
static uint32_t stock_source[6];                /* the pane's own picture entry, put back on unload */
static int painted;                             /* the bitmap shows (record, generation) */
static int blank;                               /* the bitmap shows the note */
static void *painted_record;
static uint32_t painted_generation;

static int disk_mode(void)
{
    return App && (RV_FIELD(App, App_in_disk_mode, uint8_t) || RV_FIELD(App, App_disk_mode_requested, uint8_t));
}

static uint32_t *pixels(void)
{
    return (uint32_t *)(picture + BMap_payload);
}

/* The note as the pane draws it: its coverage in the pane's colour. */
static void paint_note(void)
{
    uint32_t bytes = 0;
    const uint32_t *color = ResourceBank_GetResource(UI_GetResourceBank(), RESOURCE_COLOR, NOTE_COLOR, &bytes);
    uint32_t rgb = color && bytes >= 4 ? *color & 0xffffffu : 0xffffffu;
    const uint8_t *note = ResourceBank_GetResource(UI_GetResourceBank(), Resource_BMap, NOTE_PICTURE, &bytes);
    uint32_t stride = note ? RV_FIELD(note, BMap_stride, uint16_t) : 0;
    uint32_t *to = pixels();
    if (!note || bytes < BMap_payload + stride * SIDE || stride < SIDE ||
        RV_FIELD(note, BMap_format, uint16_t) != BMapFormat_Mask8) {
        memset(to, 0, SIDE * SIDE * 4u);
        return;
    }
    for (uint32_t y = 0; y < SIDE; y++)
        for (uint32_t x = 0; x < SIDE; x++)
            *to++ = (uint32_t)note[BMap_payload + y * stride + x] << 24 | rgb;
}

/* `cover`, an RGB565 bitmap, at our size: each pixel is the average of the area it covers. ARM code, without
 * a division per pixel: it runs while the menu waits. */
__attribute__((noinline, target("arm"), optimize("O2"))) static int paint_cover(const uint8_t *cover)
{
    const int32_t *bounds = &RV_FIELD(cover, BMap_bounds, const int32_t);
    uint32_t height = (uint32_t)(bounds[2] - bounds[0]), width = (uint32_t)(bounds[3] - bounds[1]);
    uint32_t stride = RV_FIELD(cover, BMap_stride, uint16_t);
    if (RV_FIELD(cover, BMap_format, uint16_t) != BMapFormat_RGB565 || !height || !width || height > COVER_MAX ||
        width > COVER_MAX || stride < width * 2u || stride * height > COVER_BYTES)
        return 0;
    static uint32_t across[SIDE + 1], down[SIDE + 1]; /* the edges of our pixels on the cover, in 1/256 */
    for (uint32_t i = 0; i <= SIDE; i++) {
        across[i] = i * width * 256u / SIDE;
        down[i] = i * height * 256u / SIDE;
    }
    uint32_t *to = pixels();
    uint32_t narrow = width * 256u / SIDE;      /* our pixels are this wide, or one more */
    for (uint32_t y = 0; y < SIDE; y++) {
        uint32_t tall = down[y + 1] - down[y];  /* 1 / area for either width, in 1/2^32, rounded up */
        uint32_t share[2] = {0xffffffffu / (tall * narrow) + 1u, 0xffffffffu / (tall * (narrow + 1u)) + 1u};
        for (uint32_t x = 0; x < SIDE; x++) {
            uint32_t red = 0, green = 0, blue = 0;
            for (uint32_t v = down[y]; v < down[y + 1];) {
                uint32_t row = v >> 8, next_v = (row + 1u) << 8;
                if (next_v > down[y + 1])
                    next_v = down[y + 1];
                const uint16_t *from = (const uint16_t *)(cover + BMap_payload + row * stride);
                for (uint32_t h = across[x]; h < across[x + 1];) {
                    uint32_t column = h >> 8, next_h = (column + 1u) << 8;
                    if (next_h > across[x + 1])
                        next_h = across[x + 1];
                    uint32_t weight = (next_v - v) * (next_h - h), pixel = from[column];
                    red += (pixel >> 11) * weight;
                    green += (pixel >> 5 & 63u) * weight;
                    blue += (pixel & 31u) * weight;
                    h = next_h;
                }
                v = next_v;
            }
            /* An area is under 2^19 and a colour under 2^6: no overflow. */
            uint32_t part = share[across[x + 1] - across[x] - narrow];
            red = (uint32_t)((uint64_t)(red * 8u) * part >> 32);
            green = (uint32_t)((uint64_t)(green * 4u) * part >> 32);
            blue = (uint32_t)((uint64_t)(blue * 8u) * part >> 32);
            *to++ = 0xff000000u | (red | red >> 5) << 16 | (green | green >> 6) << 8 | (blue | blue >> 5);
        }
    }
    return 1;
}

/* The song's cover, 320x320 or else 128x128, read by Apple's own loader (RevisionOS's covers work here too). */
static int load_cover(void *database, uint32_t id)
{
    static const int16_t formats[] = {ArtworkFormatId_1060, ArtworkFormatId_1055};
    void *image = ArtworkDatabase_FindById(database, id);
    uint8_t *thumb = NULL;
    uint32_t at = 0;
    for (; image && at < sizeof formats / sizeof formats[0]; at++) {
        thumb = ArtworkThumb_Iter(image, NULL, formats[at]);
        if (thumb && RV_FIELD(thumb, ArtworkThumb_size, uint32_t) <= COVER_BYTES)
            break;
        thumb = NULL;
    }
    if (!thumb)
        return 0;
    void *buffer = api->alloc(self, RV_FIELD(thumb, ArtworkThumb_size, uint32_t) + THUMB_SLACK);
    if (!buffer)
        return 0;
    uint32_t view[8];                           /* an ArtworkThumbView with its memory already given */
    memset(view, 0, sizeof view);
    RV_FIELD(view, ArtworkThumbView_raw_buf, void *) = buffer;
    RV_FIELD(view, ArtworkThumbView_thumb, void *) = thumb;
    RV_FIELD(view, ArtworkThumbView_format, int16_t) = formats[at];
    ArtworkThumb_Load(view, NULL);
    const uint8_t *cover = RV_FIELD(view, ArtworkThumbView_bmap, const uint8_t *);
    int done = cover && paint_cover(cover);
    api->free(self, buffer);
    return done;
}

/* Our bitmap in the bank, and the pane's picture entry pointing at it. */
static void install(void)
{
    static const uint32_t expected[6] = {1, 12, Resource_SORC, Service_String, NOTE_PICTURE, SourceDestination_Title};
    void *bank = UI_GetResourceBank();
    uint32_t bytes = 0;
    if (picture || !bank)
        return;
    const uint32_t *source = ResourceBank_GetResource(bank, Resource_SORC, PANE_PICTURE_SOURCE, &bytes);
    if (!source || bytes != sizeof expected || memcmp(source, expected, sizeof expected))
        return;                                 /* not the pane we know: leave it alone */
    memcpy(stock_source, source, sizeof stock_source);

    /* Still there from before, when the extension was turned off and on again. */
    uint8_t *ours = ResourceBank_GetResource(bank, Resource_BMap, OUR_PICTURE, &bytes);
    if (!ours || bytes != PICTURE_BYTES) {
        uint8_t *made = api->alloc(self, PICTURE_BYTES);
        if (!made)
            return;
        RV_FIELD(made, BMap_format, uint16_t) = BMapFormat_BGRA8888;
        RV_FIELD(made, BMap_stride, uint16_t) = SIDE * 4u;
        RV_FIELD(made, BMap_depth, uint16_t) = 32;
        RV_FIELD(made, BMap_bounds + 8, int32_t) = SIDE;
        RV_FIELD(made, BMap_bounds + 12, int32_t) = SIDE;
        RV_FIELD(made, BMap_payload_bytes, uint32_t) = PICTURE_BYTES - BMap_payload;
        ResourceBank_SetResource(bank, Resource_BMap, OUR_PICTURE, made, PICTURE_BYTES);
        api->free(self, made);
        ours = ResourceBank_GetResource(bank, Resource_BMap, OUR_PICTURE, &bytes);
        if (!ours || bytes != PICTURE_BYTES)
            return;
    }
    picture = ours;
    painted = 0;
    blank = 1;
    paint_note();
    uint32_t entry[6];
    memcpy(entry, stock_source, sizeof entry);
    entry[4] = OUR_PICTURE;
    ResourceBank_SetResource(bank, Resource_SORC, PANE_PICTURE_SOURCE, entry, sizeof entry);
}

static void refresh(void)
{
    uint32_t words[MediaItem_bytes / 4];
    struct MediaItem *item = (struct MediaItem *)words;
    void *record = NULL, *database = NULL;
    uint32_t generation = 0, id = 0;
    int ready = 1;

    MediaItem_InitFromRecord(item, NULL, 0);
    void *player = rv_player_lock();
    if (RV_FIELD(player, MediaPlayer_current_track, void *)) {
        rv_player_current(player, item);
        if (MediaItem_IsValid(item)) {
            record = RV_FIELD(item, MediaItem_record, void *);
            generation = RV_FIELD(item, MediaItem_generation, uint32_t);
        }
    }
    rv_player_unlock(player);
    int same = painted && record == painted_record && generation == painted_generation;
    if (!same && record) {
        void *browser = RV_FIELD(item, MediaItem_browser, void *);
        void *owner = browser ? MediaBrowser_GetOwner(browser) : NULL;
        database = owner ? RV_FIELD(owner, OWNER_ARTWORK, void *) : NULL;
        ready = database != NULL;               /* covers not read yet just after start-up: try again later */
        id = ready ? MediaBrowser_GetRecordArtworkId(owner, record) : 0;
    }
    MediaItem_Destroy(item);
    if (same || (!ready && blank))
        return;
    blank = !id || !load_cover(database, id);
    if (blank)
        paint_note();
    painted = ready;
    painted_record = record;
    painted_generation = generation;
    api->ui_redraw(self);
}

/* (wait, quit): one turn of the UI's message loop; the screen is drawn once no message is left. */
static uint32_t on_message(uint32_t wait, uint32_t quit, const void *next)
{
    uint32_t handled = api->hook_next(next, wait, quit, 0, 0, 0, 0);
    if (!picture || !handled)
        return handled;
    if (disk_mode()) {
        painted = 0;                            /* a sync gives songs and covers new places */
        return handled;
    }
    void *manager = UI_GetLayoutManager();
    if (manager && RV_FIELD(manager, LayoutManager_layout, uint32_t) == PANE_LAYOUT)
        refresh();
    return handled;
}

static void on_setting(uint16_t key)
{
    if (key == RV_SETTING_KEY_ALL)
        install();
}

/* The pane shows Apple's note again; our bitmap stays in the bank, as a view may still point at it. */
static void on_unload(void)
{
    if (!picture)
        return;
    ResourceBank_SetResource(UI_GetResourceBank(), Resource_SORC, PANE_PICTURE_SOURCE, stock_source,
                             sizeof stock_source);
    paint_note();
    picture = NULL;
}

static const struct rv_hook hooks[] = {
    RV_HOOK_FILTER(RV_SITE_UI_ProcessMessage_call, on_message),
};

static const struct rv_descriptor extension = {
    .size = sizeof extension,
    RV_HOOKS(hooks),
    .setting_changed = on_setting,
    .unload = on_unload,
};

const struct rv_descriptor *rv_module_entry(const struct rv_api *core, rv_extension_handle handle)
{
    api = core;
    self = handle;
    return &extension;
}
