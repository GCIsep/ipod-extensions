/* SPDX-License-Identifier: GPL-3.0-only */
/* Random Album: one row in the main menu that picks an album at random and plays it from its first track to its
 * last (disc, then track number), then opens Now Playing.
 *
 * The pick: a random song of the music library, then its album (MediaRecord_album_token), so longer albums come
 * up a little more often. Albums of fewer than MIN_TRACKS songs (singles) are passed over while there are others,
 * and the album played last is not picked again straight away.
 * Library lookup and playback follow the Genius extension (itself after RevisionOS's Recently Added). */

#include "osos-2.0.5.h"
#include "rv_api.h"
#include "rv_libc.h"
#include "rv_media.h"
#include "rv_menus.h"
#include "rv_ui.h"
#include <stddef.h>
#include <stdint.h>

#define MAX_TRACKS 200u
#define MIN_TRACKS 4u
#define TRIES 24u
#define WALK_MAX 100000u

static const struct rv_api *api;
static rv_extension_handle self;
static uint32_t rng, last_lo, last_hi;

static uint32_t next_random(void)
{
    if (!rng)
        rng = Clock_GetMicroseconds() | 1u;
    rng ^= rng << 13;
    rng ^= rng >> 17;
    rng ^= rng << 5;
    return rng;
}

static int is_music_record(const void *rec, const void *td)
{
    if (!rec || RV_FIELD(rec, MediaRecord_track_data, const void *) != td)
        return 0;
    uint32_t k = RV_FIELD(rec, MediaRecord_media_kind, uint32_t);
    uint32_t excl = MediaKind_Movie | MediaKind_MusicVideo | MediaKind_TVShow | MediaKind_Rental;
    return (k == 0u || (k & MediaKind_Music) != 0u) && (k & excl) == 0u &&
           RV_FIELD(rec, MediaRecord_entries, void *) != NULL &&
           (RV_FIELD(rec, MediaRecord_album_token, uint32_t) | RV_FIELD(rec, MediaRecord_album_token + 4, uint32_t));
}

static uint32_t count_music(void *td)
{
    uint32_t n = 0;
    void *rec = RV_FIELD(td, TrackData_first_record, void *);
    for (uint32_t steps = 0; rec && steps < WALK_MAX; steps++) {
        if (RV_FIELD(rec, MediaRecord_track_data, const void *) != td)
            break;
        if (is_music_record(rec, td))
            n++;
        rec = RV_FIELD(rec, MediaRecord_next, void *);
    }
    return n;
}

static void *music_at(void *td, uint32_t index)
{
    void *rec = RV_FIELD(td, TrackData_first_record, void *);
    for (uint32_t steps = 0; rec && steps < WALK_MAX; steps++) {
        if (RV_FIELD(rec, MediaRecord_track_data, const void *) != td)
            break;
        if (is_music_record(rec, td) && index-- == 0u)
            return rec;
        rec = RV_FIELD(rec, MediaRecord_next, void *);
    }
    return NULL;
}

static uint32_t order_key(const void *rec)   /* disc, then track */
{
    return (uint32_t)RV_FIELD(rec, MediaRecord_disc_number, uint16_t) << 16 |
           RV_FIELD(rec, MediaRecord_track_number, uint16_t);
}

/* The album's songs (records) into recs[], in album order. */
static uint32_t album_songs(void *td, uint32_t lo, uint32_t hi, void **recs)
{
    uint32_t c = 0;
    void *rec = RV_FIELD(td, TrackData_first_record, void *);
    for (uint32_t steps = 0; rec && c < MAX_TRACKS && steps < WALK_MAX; steps++) {
        if (RV_FIELD(rec, MediaRecord_track_data, const void *) != td)
            break;
        if (is_music_record(rec, td) && RV_FIELD(rec, MediaRecord_album_token, uint32_t) == lo &&
            RV_FIELD(rec, MediaRecord_album_token + 4, uint32_t) == hi)
            recs[c++] = rec;
        rec = RV_FIELD(rec, MediaRecord_next, void *);
    }
    for (uint32_t i = 1; i < c; i++) {           /* insertion sort, stable */
        void *r = recs[i];
        uint32_t key = order_key(r), j = i;
        while (j && order_key(recs[j - 1]) > key) {
            recs[j] = recs[j - 1];
            j--;
        }
        recs[j] = r;
    }
    return c;
}

/* Replace the playing list with the records' songs and start at the first (Genius's play_from). */
static uint32_t play_list(void **recs, uint32_t count)
{
    uint32_t added = 0;
    void *player = rv_player_lock();
    if (!player)
        return 0;
    ArtworkSession_Stop((uint8_t *)player + MediaPlayer_artwork_session);
    MediaPlayer_InitializePlaybackList(player, 0u, 3u);
    void *view = (uint8_t *)player + MediaPlayer_playback_view;
    struct MediaList *dst = RV_FIELD(view, MediaListView_list, struct MediaList *);
    struct MediaEntry *root = dst ? RV_FIELD(dst, MediaList_root, struct MediaEntry *) : NULL;
    if (MediaListView_IsValid(view) && dst && root) {
        void *td = RV_FIELD(dst, MediaList_track_data, void *);
        struct MediaEntry *tail = NULL;
        if (td)
            TrackData_AcquireStringCaches(td);
        for (uint32_t i = 0; i < count; i++) {
            struct MediaEntry *src = RV_FIELD(recs[i], MediaRecord_entries, struct MediaEntry *);
            if (!src)
                continue;
            struct MediaEntry *cursor[2] = {root, tail};
            struct MediaEntry *ins = MediaList_CopyEntryAtPosition(src, dst, cursor, 0u);
            if (ins) {
                tail = ins;
                added++;
            }
        }
        if (td)
            TrackData_ReleaseStringCaches(td);
        if (added) {
            MediaList_NotifyChanged(dst);
            MediaPlayer_ClearPreparedTrack(player);
            Audio_SetPlaybackSource(RV_FIELD(player, MediaPlayer_playback_source, void *));
            MediaPlayer_PlayIndex(player, 0, 0u, 0u, 0u);
            if (RV_FIELD(player, MediaPlayer_current_track, void *))
                MediaPlayer_RebuildArtwork(player);
        }
    }
    rv_player_unlock(player);
    return added;
}

static void open_now_playing(const struct rv_context *ctx)
{
    if (App)
        App_SyncCurrentItem(App);
    if (NowPlayingModel_Instance)
        NowPlayingModel_RefreshCurrentItem(NowPlayingModel_Instance);
    void *np = ControllerRegistry_InvokeControllerFactory(UI_GetControllerRegistry(), "TMediaNowPlayingCntlr",
                                                          "TMediaNowPlayingCntlr");
    if (np && ctx && ctx->controller) {
        void (*push)(void *, void *) =
            *(void **)((uint8_t *)*(void **)ctx->controller + ScreenController_push_method);
        push(ctx->controller, np);
    }
}

static uint32_t pick_and_play(void *td)
{
    uint32_t n = count_music(td);
    if (!n)
        return 0;
    void **recs = api->alloc(self, MAX_TRACKS * (uint32_t)sizeof *recs);
    if (!recs)
        return 0;
    uint32_t got = 0, fallback_lo = 0, fallback_hi = 0;
    for (uint32_t t = 0; t < TRIES && !got; t++) {
        void *rec = music_at(td, next_random() % n);
        if (!rec)
            continue;
        uint32_t lo = RV_FIELD(rec, MediaRecord_album_token, uint32_t);
        uint32_t hi = RV_FIELD(rec, MediaRecord_album_token + 4, uint32_t);
        if (lo == last_lo && hi == last_hi && n > 1u)
            continue;                                /* not the same album twice in a row */
        if (!fallback_lo && !fallback_hi) {
            fallback_lo = lo;
            fallback_hi = hi;
        }
        uint32_t c = album_songs(td, lo, hi, recs);
        if (c >= MIN_TRACKS) {
            got = c;
            last_lo = lo;
            last_hi = hi;
        }
    }
    if (!got && (fallback_lo || fallback_hi)) {      /* only singles came up: play one anyway */
        got = album_songs(td, fallback_lo, fallback_hi, recs);
        last_lo = fallback_lo;
        last_hi = fallback_hi;
    }
    uint32_t played = got ? play_list(recs, got) : 0;
    api->free(self, recs);
    return played;
}

static void start(const struct rv_context *ctx)
{
    if (!ctx || !ctx->controller ||
        !MusicMenu_ConfigureLibraryBrowser(ctx->controller, MediaKind_Music, 0, 1, LibraryGrouping_Albums,
                                           LibrarySort_Artist, 0))
        return;
    void *model = LibraryBrowser_Create(0);
    if (!model)
        return;
    void *ref = NULL;
    LibraryModelRef_Init(&ref, model, 0);
    void *browser = RV_FIELD(model, LibraryBrowser_browser, void *);
    void *owner = browser ? MediaBrowser_GetOwner(browser) : NULL;
    void *td = owner ? RV_FIELD(owner, MediaBrowser_track_data, void *) : NULL;
    uint32_t played = 0;
    if (td && RV_FIELD(td, TrackData_magic, uint32_t) == TrackData_MagicValue)
        played = pick_and_play(td);
    LibraryModelRef_Release(&ref);
    if (played)
        open_now_playing(ctx);
}

static const struct rv_menu_entry entries[] = {
    RV_MENU_ENTRY(RV_MENU_MAIN, RV_MAIN_PLAYLISTS, RV_ROW_ACTION("Random Album", start),
                  .preview = RV_PREVIEW_MUSIC),
};

static const struct rv_descriptor extension = {
    .size = sizeof extension,
    RV_ENTRIES(entries),
};

const struct rv_descriptor *rv_module_entry(const struct rv_api *rv_api, rv_extension_handle handle)
{
    api = rv_api;
    self = handle;
    rng = 0;
    last_lo = last_hi = 0;
    return &extension;
}
