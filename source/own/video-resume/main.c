/* SPDX-License-Identifier: GPL-3.0-only
 * Video Resume: movies and TV episodes continue where they were stopped.
 *
 * Apple's own resume needs the track's "remember position" flag (mhit 0xa6), which RevisionOS Folder Sync keeps
 * off for videos (the OS bootlooped on it after a play). This leaves the library alone: a 2 s timer notes the
 * position of the video playing, by its persistent id, in /Revola/Data/Extensions/video-resume/positions.txt
 * ("<persistent id hex> <ms>" per line, also read by the PC sync), and when a video starts from the beginning with
 * a position kept for it, seeks there, 5 s back. Played to its last minute, the position is dropped, so the next
 * play starts over.
 *
 * Continue Watching (0.2.0), in the Videos menu: the videos with a kept position, most recently watched first,
 * with the show and the time left; Select plays one (the resume above then seeks to where it stopped). The
 * library is reached as RevisionOS's iAP2 extension does (App -> browser -> owner -> track data); playback follows
 * the Genius extension.
 *
 * Next Episode (0.3.0): in the last 3 minutes of a TV episode that is the last thing in the playing list, the
 * show's next episode is added after it (as RevisionOS's Playback Queue adds a song at the end), so it plays on.
 * Next = the same show's episode whose file path comes next in natural order (Folder Sync files episodes as
 * /TV Shows/<show>/Season N/SnnEnn Title.m4v, so this is season then episode). Not in a shuffled or reversed
 * list.
 *
 * Screen on during video (0.3.0): while a video plays (not paused), the power controller is told of user activity
 * every 2 s, as a button press would, so the backlight doesn't go off mid-movie. Paused, it goes off as usual. */

#include "osos-2.0.5.h"
#include "rv_api.h"
#include "rv_libc.h"
#include "rv_media.h"
#include "rv_menus.h"
#include "rv_sites.h"
#include "rv_ui.h"

#define TICK_MS        2000U
#define SAVE_TICKS     15U          /* while playing, written every 30 s */
#define MAX_ENTRIES    200U
#define FILE_NAME      "positions.txt"
#define MIN_DURATION   (3U * 60U * 1000U)   /* shorter videos always start over */
#define MIN_KEEP       15000U       /* positions before 15 s are not kept */
#define END_MARGIN     60000U       /* within the last minute: watched */
#define BACK_MS        5000U        /* resume a little before where it stopped */
#define CW_MAX         30U          /* rows in Continue Watching */
#define CW_TITLE       64U
#define CW_DETAIL      64U
#define WALK_MAX       100000U
#define POWER_EVENT_USER_ACTIVITY 22U   /* PowerController: user activity (RevisionOS hold-standby-clock) */

struct entry {
    uint32_t hi, lo;   /* persistent id */
    uint32_t ms;
};

static const struct rv_api *api;
static rv_extension_handle self;
static struct rv_timer *timer;

static struct entry table[MAX_ENTRIES];
static uint32_t count;
static uint8_t loaded, dirty;

static uint8_t have_cur, resume_pending, waited;
static uint32_t cur_hi, cur_lo, last_pos, ticks;

/* ---------------------------------------------------------------- the table */

static struct entry *find(uint32_t hi, uint32_t lo)
{
    for (uint32_t i = 0; i < count; i++)
        if (table[i].hi == hi && table[i].lo == lo)
            return &table[i];
    return NULL;
}

static void drop(uint32_t hi, uint32_t lo)
{
    struct entry *e = find(hi, lo);
    if (!e)
        return;
    uint32_t i = (uint32_t)(e - table);
    memmove(&table[i], &table[i + 1], (count - i - 1) * sizeof table[0]);
    count--;
    dirty = 1;
}

static void put(uint32_t hi, uint32_t lo, uint32_t ms)
{
    struct entry *e = find(hi, lo);
    if (e) {
        uint32_t i = (uint32_t)(e - table);
        if (i + 1U != count) {                      /* most recently watched last (Continue Watching's order) */
            memmove(&table[i], &table[i + 1], (count - i - 1) * sizeof table[0]);
            table[count - 1].hi = hi;
            table[count - 1].lo = lo;
            table[count - 1].ms = ms;
            dirty = 1;
        } else if (e->ms != ms) {
            e->ms = ms;
            dirty = 1;
        }
        return;
    }
    if (count == MAX_ENTRIES) {                     /* full: forget the oldest */
        memmove(&table[0], &table[1], (count - 1) * sizeof table[0]);
        count--;
    }
    table[count].hi = hi;
    table[count].lo = lo;
    table[count].ms = ms;
    count++;
    dirty = 1;
}

/* ---------------------------------------------------------------- the file */

static int hexval(char c)
{
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

static void load(void)
{
    loaded = 1;
    count = 0;
    struct rv_file *f = NULL;
    if (api->file_open(self, FILE_NAME, RV_FILE_READ, &f) != RV_OK || !f)
        return;
    char *buf = api->alloc(self, MAX_ENTRIES * 28U + 1U);
    if (buf) {
        uint32_t got = 0;
        if (api->file_read(self, f, buf, MAX_ENTRIES * 28U, &got) != RV_OK)
            got = 0;
        buf[got] = '\0';
        const char *p = buf;
        while (*p && count < MAX_ENTRIES) {
            uint32_t hi = 0, lo = 0, ms = 0;
            int n = 0, h;
            while ((h = hexval(*p)) >= 0 && n < 16) {
                if (n < 8) hi = (hi << 4) | (uint32_t)h; else lo = (lo << 4) | (uint32_t)h;
                p++;
                n++;
            }
            int ok = n == 16 && *p == ' ';
            if (ok) {
                p++;
                while (*p >= '0' && *p <= '9' && ms < 100000000U)
                    ms = ms * 10U + (uint32_t)(*p++ - '0');
            }
            if (ok && ms) {
                table[count].hi = hi;
                table[count].lo = lo;
                table[count].ms = ms;
                count++;
            }
            while (*p && *p != '\n') p++;
            if (*p) p++;
        }
        api->free(self, buf);
    }
    api->file_close(self, f);
}

static void save(void)
{
    if (!dirty)
        return;
    static const char hex[] = "0123456789abcdef";
    char *buf = api->alloc(self, count * 28U + 1U);
    if (!buf && count)
        return;
    uint32_t n = 0;
    for (uint32_t i = 0; i < count; i++) {
        for (int k = 7; k >= 0; k--) buf[n++] = hex[(table[i].hi >> (k * 4)) & 0xfu];
        for (int k = 7; k >= 0; k--) buf[n++] = hex[(table[i].lo >> (k * 4)) & 0xfu];
        buf[n++] = ' ';
        char d[11];
        int m = 0;
        uint32_t v = table[i].ms;
        do { d[m++] = (char)('0' + v % 10U); v /= 10U; } while (v && m < 10);
        while (m) buf[n++] = d[--m];
        buf[n++] = '\n';
    }
    api->file_delete(self, FILE_NAME);
    struct rv_file *f = NULL;
    if (n && api->file_open(self, FILE_NAME, RV_FILE_WRITE, &f) == RV_OK && f) {
        if (api->file_write(self, f, buf, n) == RV_OK)
            dirty = 0;
        api->file_close(self, f);
    } else if (!n) {
        dirty = 0;
    }
    if (buf)
        api->free(self, buf);
    ticks = 0;
}

/* ---------------------------------------------------------------- the player */

static int is_video(const void *rec)
{
    uint32_t k = RV_FIELD(rec, MediaRecord_media_kind, uint32_t);
    return (k & (MediaKind_Movie | MediaKind_TVShow | MediaKind_Rental)) != 0u;
}

static void *library(void);
static void copy_text(const struct MediaItem *item, uint32_t slot, char *dst, uint32_t cap);

/* ---------------------------------------------------------------- Next Episode */

#define NEXT_LEAD_MS (3U * 60U * 1000U)
#define PATH_MAX_LEN 160U

static uint32_t next_hi, next_lo;   /* the episode Next Episode last looked after (once per episode) */
static uint8_t next_tried;

static char lower(char c)
{
    return c >= 'A' && c <= 'Z' ? (char)(c - 'A' + 'a') : c;
}

/* Natural order, case-insensitive: "Season 2" before "Season 10", "S01E09" before "S01E10". */
static int natural_cmp(const char *a, const char *b)
{
    while (*a && *b) {
        if (*a >= '0' && *a <= '9' && *b >= '0' && *b <= '9') {
            while (*a == '0') a++;
            while (*b == '0') b++;
            const char *sa = a, *sb = b;
            while (*a >= '0' && *a <= '9') a++;
            while (*b >= '0' && *b <= '9') b++;
            if (a - sa != b - sb)
                return (int)(a - sa) - (int)(b - sb);
            for (; sa < a; sa++, sb++)
                if (*sa != *sb)
                    return *sa - *sb;
            continue;
        }
        char x = lower(*a), y = lower(*b);
        if (x != y)
            return x - y;
        a++;
        b++;
    }
    return lower(*a) - lower(*b);
}

/* The show's episode after `cur` (by path), or NULL. Player locked by the caller. */
static void *find_next_episode(const struct MediaItem *cur, const void *cur_rec)
{
    void *td = library();
    if (!td)
        return NULL;
    static char show[64], path[PATH_MAX_LEN], best_path[PATH_MAX_LEN], s[64], p[PATH_MAX_LEN];   /* off the timer's stack */
    copy_text(cur, MediaItem_show_name_method, show, sizeof show);
    copy_text(cur, MediaItem_path_method, path, sizeof path);
    if (!show[0] || !path[0])
        return NULL;
    void *best = NULL;
    best_path[0] = 0;
    TrackData_AcquireStringCaches(td);
    _Alignas(4) uint8_t item_buf[MediaItem_bytes];
    struct MediaItem *item = (struct MediaItem *)item_buf;
    void *rec = RV_FIELD(td, TrackData_first_record, void *);
    for (uint32_t steps = 0; rec && steps < WALK_MAX; steps++) {
        if (RV_FIELD(rec, MediaRecord_track_data, const void *) != td)
            break;
        if (rec != cur_rec && (RV_FIELD(rec, MediaRecord_media_kind, uint32_t) & MediaKind_TVShow) &&
            RV_FIELD(rec, MediaRecord_entries, void *)) {
            MediaItem_InitFromRecord(item, rec, 0);
            if (rv_item_valid(item)) {
                copy_text(item, MediaItem_show_name_method, s, sizeof s);
                if (!strcmp(s, show)) {
                    copy_text(item, MediaItem_path_method, p, sizeof p);
                    if (p[0] && natural_cmp(p, path) > 0 && (!best || natural_cmp(p, best_path) < 0)) {
                        best = rec;
                        rv_copy_utf8(best_path, sizeof best_path, p);
                    }
                }
            }
            MediaItem_Destroy(item);
        }
        rec = RV_FIELD(rec, MediaRecord_next, void *);
    }
    TrackData_ReleaseStringCaches(td);
    return best;
}

/* The playing list, if the current episode is its last entry and the list is a plain one (not shuffled or
 * reversed): the show's next episode goes after it. Player locked by the caller. */
static void queue_next_episode(void *player, const struct MediaItem *cur, const void *cur_rec)
{
    void *view = (uint8_t *)player + MediaPlayer_playback_view;
    if (!MediaListView_IsValid(view))
        return;
    struct MediaList *list = RV_FIELD(view, MediaListView_list, struct MediaList *);
    struct MediaEntry *root = list ? RV_FIELD(list, MediaList_root, struct MediaEntry *) : NULL;
    if (!root || !(RV_FIELD(list, MediaList_flags, uint8_t) & MediaListFlags_PlaybackList) ||
        (RV_FIELD(list, MediaList_flags, uint8_t) & MediaListFlags_Shuffled) ||
        (RV_FIELD(list, MediaList_order_flags, uint8_t) & MediaListOrderFlags_Reversed))
        return;
    uint32_t n = RV_FIELD(root, MediaEntry_groups, uint32_t);   /* the core keeps the track count here */
    int32_t index = RV_FIELD(player, MediaPlayer_current_index, int32_t);
    if (!n || index < 0 || (uint32_t)index + 1U != n)
        return;                                    /* something already plays after it */
    struct MediaEntry *last = PlaybackList_GetEntryByIndex(view, index);
    if (!last || RV_FIELD(last, MediaEntry_parent, struct MediaEntry *) != root)
        return;
    void *next = find_next_episode(cur, cur_rec);
    struct MediaEntry *src = next ? RV_FIELD(next, MediaRecord_entries, struct MediaEntry *) : NULL;
    if (!src)
        return;
    ArtworkSession_Stop((uint8_t *)player + MediaPlayer_artwork_session);
    void *td = RV_FIELD(list, MediaList_track_data, void *);
    if (td)
        TrackData_AcquireStringCaches(td);
    struct MediaEntry *cursor[2] = {root, last};
    struct MediaEntry *added = MediaList_CopyEntryAtPosition(src, list, cursor, 0u);
    if (td)
        TrackData_ReleaseStringCaches(td);
    if (RV_FIELD(player, MediaPlayer_current_track, void *))
        MediaPlayer_RebuildArtwork(player);
    if (added) {                                   /* the prepared next track and the source's order are stale */
        MediaPlayer_ClearPreparedTrack(player);
        Audio_SetPlaybackSource(RV_FIELD(player, MediaPlayer_playback_source, void *));
    }
}

static void tick(void *arg)
{
    (void)arg;
    if (!loaded)
        load();

    uint32_t cur_words[MediaItem_bytes / 4];
    struct MediaItem *cur = (struct MediaItem *)cur_words;
    int video = 0;
    uint32_t hi = 0, lo = 0, pos = 0, dur = 0;

    MediaItem_InitFromRecord(cur, NULL, 0);
    void *player = rv_player_lock();
    if (player && RV_FIELD(player, MediaPlayer_current_track, void *)) {
        rv_player_current(player, cur);
        if (MediaItem_IsValid(cur)) {
            void *rec = RV_FIELD(cur, MediaItem_record, void *);
            if (rec && is_video(rec)) {
                dur = rv_item_value(cur, MediaItem_duration_method);
                if (dur >= MIN_DURATION) {
                    video = 1;
                    lo = RV_FIELD(rec, MediaRecord_persistent_id, uint32_t);
                    hi = RV_FIELD(rec, MediaRecord_persistent_id + 4, uint32_t);
                    pos = MediaPlayer_GetPosition(player);
                    if ((RV_FIELD(rec, MediaRecord_media_kind, uint32_t) & MediaKind_TVShow) &&
                        pos + NEXT_LEAD_MS >= dur && pos > 0U &&
                        (!next_tried || next_hi != hi || next_lo != lo)) {
                        next_tried = 1;                /* once per episode */
                        next_hi = hi;
                        next_lo = lo;
                        queue_next_episode(player, cur, rec);
                    }
                }
            }
        }
    }

    if (video && (!have_cur || hi != cur_hi || lo != cur_lo)) {   /* another video started */
        if (dirty)
            save();
        have_cur = 1;
        cur_hi = hi;
        cur_lo = lo;
        resume_pending = 1;
        waited = 0;
        last_pos = pos;
    }

    if (video && resume_pending) {
        if (pos >= 3000U) {
            resume_pending = 0;                    /* already elsewhere: Apple's resume or a scrub */
        } else if (pos > 0U || ++waited >= 2U) {   /* playing (or given a moment): seek once */
            resume_pending = 0;
            struct entry *e = find(hi, lo);
            if (e && e->ms > MIN_KEEP && e->ms + END_MARGIN < dur) {
                uint32_t to = e->ms > BACK_MS ? e->ms - BACK_MS : 0U;
                MediaPlayer_Seek(player, to);
                pos = to;
            }
        }
    } else if (video && pos != last_pos) {          /* playing on */
        if (pos + END_MARGIN >= dur)
            drop(hi, lo);                          /* watched: next time from the start */
        else if (pos > MIN_KEEP)
            put(hi, lo, pos);
    }
    if (player)
        rv_player_unlock(player);
    MediaItem_Destroy(cur);

    /* 0.3.0: keep the screen lit while a video plays (moving on, not paused). On this firmware the backlight went
     * off mid-movie after the Backlight time; this is what a button press tells the power controller. */
    if (video && pos != last_pos) {
        void *pc = PowerController_Get();
        if (pc)
            PowerController_PostEvent(pc, POWER_EVENT_USER_ACTIVITY);
    }

    if (!video) {
        if (have_cur && dirty)
            save();                                /* stopped, or music now */
        have_cur = 0;
    } else if (dirty && (pos == last_pos || ++ticks >= SAVE_TICKS)) {
        save();                                    /* paused, or every 30 s */
    }
    last_pos = pos;
}


/* ---------------------------------------------------------------- Continue Watching */

struct cw_row {
    struct MediaEntry *entry;
    char title[CW_TITLE];
    char detail[CW_DETAIL];
};
static struct cw_row *rows;
static uint32_t row_count;

static void cw_release(void)
{
    if (rows)
        api->free(self, rows);
    rows = NULL;
    row_count = 0;
}

static void *library(void)
{
    if (!App)
        return NULL;
    void *browser = RV_FIELD(App, App_browser, void *);
    void *owner = browser ? MediaBrowser_GetOwner(browser) : NULL;
    void *td = owner ? RV_FIELD(owner, MediaBrowser_track_data, void *) : NULL;
    return td && RV_FIELD(td, TrackData_magic, uint32_t) == TrackData_MagicValue ? td : NULL;
}

static void copy_text(const struct MediaItem *item, uint32_t slot, char *dst, uint32_t cap)
{
    dst[0] = 0;
    _Alignas(4) uint8_t ns_raw[NativeString_bytes];
    struct NativeString *ns = (struct NativeString *)ns_raw;
    const char *t = rv_item_text(item, slot, ns);
    if (t)
        rv_copy_utf8(dst, cap, t);
    NativeString_Destroy(ns);
}

static void left_text(char *out, uint32_t cap, uint32_t pos, uint32_t dur)
{
    uint32_t min = dur > pos ? (dur - pos + 59999U) / 60000U : 0U;
    if (min >= 60U)
        rv_format(out, cap, "%uh %02u left", (unsigned)(min / 60U), (unsigned)(min % 60U));
    else
        rv_format(out, cap, "%u min left", (unsigned)min);
}

/* rows[] from the table, newest first, for the videos the library still has. One walk over the library. */
static void cw_build(void)
{
    cw_release();
    if (!loaded)
        load();
    void *td = library();
    if (!td || !count)
        return;
    rows = api->alloc(self, CW_MAX * (uint32_t)sizeof *rows);
    void **found = api->alloc(self, count * (uint32_t)sizeof(void *));
    if (!rows || !found) {
        if (found)
            api->free(self, found);
        cw_release();
        return;
    }
    memset(found, 0, count * sizeof(void *));
    uint32_t left = count;
    void *rec = RV_FIELD(td, TrackData_first_record, void *);
    for (uint32_t steps = 0; rec && left && steps < WALK_MAX; steps++) {
        if (RV_FIELD(rec, MediaRecord_track_data, const void *) != td)
            break;
        if (is_video(rec) && RV_FIELD(rec, MediaRecord_entries, void *)) {
            uint32_t lo = RV_FIELD(rec, MediaRecord_persistent_id, uint32_t);
            uint32_t hi = RV_FIELD(rec, MediaRecord_persistent_id + 4, uint32_t);
            for (uint32_t i = 0; i < count; i++)
                if (!found[i] && table[i].hi == hi && table[i].lo == lo) {
                    found[i] = rec;
                    left--;
                    break;
                }
        }
        rec = RV_FIELD(rec, MediaRecord_next, void *);
    }
    TrackData_AcquireStringCaches(td);
    _Alignas(4) uint8_t item_buf[MediaItem_bytes];
    struct MediaItem *item = (struct MediaItem *)item_buf;
    for (uint32_t k = count; k-- > 0 && row_count < CW_MAX;) {
        if (!found[k])
            continue;
        struct cw_row *r = &rows[row_count];
        MediaItem_InitFromRecord(item, found[k], 0);
        if (rv_item_valid(item)) {
            char show[40], when[24];
            copy_text(item, MediaItem_title_method, r->title, CW_TITLE);
            copy_text(item, MediaItem_show_name_method, show, sizeof show);
            left_text(when, sizeof when, table[k].ms, rv_item_value(item, MediaItem_duration_method));
            if (show[0])
                rv_format(r->detail, CW_DETAIL, "%s \xc2\xb7 %s", show, when);
            else
                rv_copy_utf8(r->detail, CW_DETAIL, when);
            if (!r->title[0])
                rv_copy_utf8(r->title, CW_TITLE, "Untitled video");
            r->entry = RV_FIELD(found[k], MediaRecord_entries, struct MediaEntry *);
            row_count++;
        }
        MediaItem_Destroy(item);
    }
    TrackData_ReleaseStringCaches(td);
    api->free(self, found);
}

static int cw_play(const struct rv_context *ctx, struct MediaEntry *src)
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
    if (MediaListView_IsValid(view) && dst && root && src) {
        void *td = RV_FIELD(dst, MediaList_track_data, void *);
        if (td)
            TrackData_AcquireStringCaches(td);
        struct MediaEntry *cursor[2] = {root, NULL};
        if (MediaList_CopyEntryAtPosition(src, dst, cursor, 0u))
            added = 1;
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
    if (!added)
        return 0;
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
    return 1;
}

static void cw_open(const struct rv_context *ctx)
{
    (void)ctx;
    if (dirty)
        save();
    cw_build();
    api->ui_push(self, "continue", NULL);
}

static uint32_t cw_rows(const struct rv_context *ctx)
{
    (void)ctx;
    return row_count ? row_count : 1u;
}

static const char *cw_row(const struct rv_context *ctx, uint32_t index, const char **detail)
{
    (void)ctx;
    if (!row_count) {
        *detail = "Videos you stop halfway show up here";
        return "Nothing to continue";
    }
    *detail = rows[index].detail;
    return rows[index].title;
}

static int cw_select(const struct rv_context *ctx, uint32_t index)
{
    if (index < row_count)
        cw_play(ctx, rows[index].entry);
    return 0;
}

static void cw_closed(const struct rv_context *ctx)
{
    (void)ctx;
    cw_release();
}

static const struct rv_screen screens[] = {
    RV_SCREEN_DYNAMIC_LIST("continue", "Continue Watching", cw_rows, cw_row, cw_select,
                           .dynamic.detail = RV_DETAIL_BELOW, .closed = cw_closed),
};

static const struct rv_menu_entry entries[] = {
    RV_MENU_ENTRY(RV_MENU_VIDEOS, RV_VIDEOS_MOVIES, RV_ROW_ACTION("Continue Watching", cw_open)),
};

/* Leaving disk mode: the PC may have written positions (from Jellyfin): read the file again. */
static uint32_t on_disk_mode_exit(const void *next)
{
    if (dirty)
        save();
    loaded = 0;
    have_cur = 0;
    next_tried = 0;                                /* the library was rebuilt: records moved */
    return api->hook_next(next, 0, 0, 0, 0, 0, 0);
}

static const struct rv_hook hooks[] = {
    RV_HOOK_FILTER(RV_SITE_DiskModeExit_PopToMainScreen_call, on_disk_mode_exit),
};

static void on_unload(void)
{
    if (dirty)
        save();
    cw_release();
    timer = NULL;                                  /* the core stops a module's timers before it unloads */
    loaded = have_cur = 0;
}

static const struct rv_descriptor extension = {
    .size = sizeof extension,
    .unload = on_unload,
    RV_HOOKS(hooks),
    RV_SCREENS(screens),
    RV_ENTRIES(entries),
};

const struct rv_descriptor *rv_module_entry(const struct rv_api *core, rv_extension_handle handle)
{
    api = core;
    self = handle;
    timer = api->timer_start(self, TICK_MS, 1, tick, NULL);
    return &extension;
}
