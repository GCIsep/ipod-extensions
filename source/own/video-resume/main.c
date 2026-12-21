/* SPDX-License-Identifier: GPL-3.0-only
 * Video Resume: movies and TV episodes continue where they were stopped.
 *
 * Apple's own resume needs the track's "remember position" flag (mhit 0xa6), which RevisionOS Folder Sync keeps
 * off for videos (the OS bootlooped on it after a play). This leaves the library alone: a 2 s timer notes the
 * position of the video playing, by its persistent id, in /Revola/Data/Extensions/video-resume/positions.txt
 * ("<persistent id hex> <ms>" per line, also read by the PC sync), and when a video starts from the beginning with
 * a position kept for it, seeks there, 5 s back. Played to its last minute, the position is dropped, so the next
 * play starts over. */

#include "osos-2.0.5.h"
#include "rv_api.h"
#include "rv_libc.h"
#include "rv_media.h"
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
        if (e->ms != ms) {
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

    if (!video) {
        if (have_cur && dirty)
            save();                                /* stopped, or music now */
        have_cur = 0;
    } else if (dirty && (pos == last_pos || ++ticks >= SAVE_TICKS)) {
        save();                                    /* paused, or every 30 s */
    }
    last_pos = pos;
}

/* Leaving disk mode: the PC may have written positions (from Jellyfin): read the file again. */
static uint32_t on_disk_mode_exit(const void *next)
{
    if (dirty)
        save();
    loaded = 0;
    have_cur = 0;
    return api->hook_next(next, 0, 0, 0, 0, 0, 0);
}

static const struct rv_hook hooks[] = {
    RV_HOOK_FILTER(RV_SITE_DiskModeExit_PopToMainScreen_call, on_disk_mode_exit),
};

static void on_unload(void)
{
    if (dirty)
        save();
    timer = NULL;                                  /* the core stops a module's timers before it unloads */
    loaded = have_cur = 0;
}

static const struct rv_descriptor extension = {
    .size = sizeof extension,
    .unload = on_unload,
    RV_HOOKS(hooks),
};

const struct rv_descriptor *rv_module_entry(const struct rv_api *core, rv_extension_handle handle)
{
    api = core;
    self = handle;
    timer = api->timer_start(self, TICK_MS, 1, tick, NULL);
    return &extension;
}
