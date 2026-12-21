/* SPDX-License-Identifier: GPL-3.0-only */
/* Song Stats: a stats view inside Now Playing's center-click cycle (0.4.0).
 *
 * Center on the last page of the cycle (Shuffle, or the lyrics page after it) brings Now Playing back to its
 * normal view, as before; Song Stats then shows the song's stats in place of the title, artist and album lines:
 *     12 plays · 1 h 12 min
 *     Last played yesterday
 *     Added 4 Mar 2025 · 3 skips
 * The next center press puts the song's lines back (that press is used up, so it doesn't also open Scrub), and
 * so do Menu, another song and 15 seconds.
 *
 * How:
 *  - Center presses reach NowPlaying_DispatchAction as an action per page: the layouts map button.select.up to
 *    "HandleSelectProgress" (normal view), "HandleSelectScrub", "HandleSelectRating", "HandleSelectGenius",
 *    "HandleSelectShuffleSlider", "HandleSelectExtraInfo" (lyrics), and Menu to "HandleMenuKey". They come
 *    through RevisionOS's NowPlaying_SecondaryAction_slot (and the plain NowPlaying_Action_slot is hooked too).
 *    The controller's layout word (NowPlayingController_layout) seen at a "HandleSelectProgress" marks the
 *    normal view; the stats show only once the cycle is back on it.
 *  - The lines come from NowPlayingModel::GetProperty, a vtable slot RevisionOS 1.80 has no site for: Song Stats
 *    takes it only while it holds Apple's function and puts it back on unload. Text comes back as a C string
 *    (Property_String). Each line's property id is learned from a song whose title, artist and album differ
 *    (0.1.x matched by text alone and put stats on the title of songs named like their album).
 *  - NowPlayingModel_RefreshCurrentItem redraws the lines when the view switches.
 * Music only. Built with -DSONG_STATS_DIAG, it writes what it sees to actions.txt and trace.txt in its data folder.
 *
 * 0.2.x/0.3.0 opened a separate screen instead (janky: it closed at once and Select on it crashed). */

#include "osos-2.0.5.h"
#include "rv_api.h"
#include "rv_libc.h"
#include "rv_media.h"
#include "rv_sites.h"
#include "rv_ui.h"
#include <stddef.h>
#include <stdint.h>

#define NP_PROPERTY_SLOT 0x08998708u      /* NowPlayingModel vtable: GetProperty (RepriseOS osos-2.0.5.h) */
#define NP_GET_PROPERTY 0x081eda2cu       /* NowPlayingModel_GetProperty, what the slot holds in osos 2.0.5 */
#define DOT " \xc2\xb7 "                  /* " · " */
#define SHOW_MS 15000u                    /* the stats go back to the song's lines after this */
#define TEXT_US 1000000u                  /* the song's texts are read again at most once a second */
#define SAME_PRESS_US 150000u             /* one press may come through both action sites */
#define QUERY_ARGUMENT 0xdeadbeefu        /* NowPlaying_DispatchAction: "do you handle this?", no action */

typedef int (*property_fn)(void *model, uint32_t type, uint32_t property, uintptr_t *out);

static const struct rv_api *core;
static rv_extension_handle me;
static property_fn apple;

/* ---- diagnostics, only with -DSONG_STATS_DIAG (0.4.6: off in normal builds): the last TRACE_MAX events in
 * order to trace.txt, and the action names seen to actions.txt, every 10 s. */
#ifdef SONG_STATS_DIAG
#define TRACE_MAX 48u
static char trace_line[TRACE_MAX][40];
static uint32_t trace_next, trace_total, trace_written;
#endif

static void trace(const char *what, uint32_t value)
{
#ifndef SONG_STATS_DIAG
    (void)what;
    (void)value;
#else
    rv_format(trace_line[trace_next], sizeof trace_line[0], "%lu %s %lx",
              (unsigned long)(Clock_GetMicroseconds() >> 10), what, (unsigned long)value);
    trace_next = trace_next + 1u == TRACE_MAX ? 0u : trace_next + 1u;
    trace_total++;
#endif
}

static const char *const months[] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun",
                                     "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};

/* ---------------------------------------------------------------- dates */

static int32_t day_number(uint32_t y, uint32_t m, uint32_t d)   /* days since 1 Mar 0000 (civil calendar) */
{
    if (m <= 2) {
        y--;
        m += 12;
    }
    return (int32_t)(365u * y + y / 4u - y / 100u + y / 400u + (153u * (m - 3u) + 2u) / 5u + d);
}

/* One of the item's dates (last played, last skipped, added) into a DateTime; 0 if it has none. */
static int item_date(const void *item, uint32_t record_field, uint32_t method, uint8_t *dt)
{
    if (!RV_FIELD(RV_FIELD(item, MediaItem_record, void *), record_field, uint32_t))
        return 0;
    typedef int (*getter)(void *, const void *);
    memset(dt, 0, DateTime_bytes);
    RV_FIELD(RV_FIELD(item, 0, void *), method, getter)(dt, item);
    uint32_t y = RV_FIELD(dt, DateTime_year, uint16_t);
    return y >= 1990 && dt[DateTime_month] >= 1 && dt[DateTime_month] <= 12;
}

/* "today", "yesterday", "5d ago", "12 Dec", "12 Dec 25" (short, for Now Playing's lines, 0.4.5) */
static void say_date(const uint8_t *dt, char *out, uint32_t cap)
{
    _Alignas(4) uint8_t now[DateTime_bytes] = {0};
    RTC_ReadDateTime((struct DateTime *)now);
    uint32_t y = RV_FIELD(dt, DateTime_year, uint16_t), ny = RV_FIELD(now, DateTime_year, uint16_t);
    int32_t d = day_number(ny, now[DateTime_month], now[DateTime_day]) -
                day_number(y, dt[DateTime_month], dt[DateTime_day]);
    if (d <= 0)
        rv_copy_utf8(out, cap, "today");
    else if (d == 1)
        rv_copy_utf8(out, cap, "yesterday");
    else if (d < 7)
        rv_format(out, cap, "%dd ago", (int)d);
    else if (y == ny)
        rv_format(out, cap, "%u %s", (unsigned)dt[DateTime_day], months[dt[DateTime_month] - 1]);
    else
        rv_format(out, cap, "%u %s %02u", (unsigned)dt[DateTime_day], months[dt[DateTime_month] - 1],
                  (unsigned)(y % 100u));
}

static int is_music(const void *item)
{
    void *rec = RV_FIELD(item, MediaItem_record, void *);
    if (!rec)
        return 0;
    uint32_t k = RV_FIELD(rec, MediaRecord_media_kind, uint32_t);
    uint32_t other = MediaKind_Movie | MediaKind_MusicVideo | MediaKind_TVShow | MediaKind_Rental;
    return (k == 0u || (k & MediaKind_Music) != 0u) && (k & other) == 0u;
}

/* ---------------------------------------------------------------- the song playing */

static char title[128], artist[128], shown_artist[128], album[128];
static uint32_t song_lo, song_hi, texts_at;
static int have_song, texts_read;

static void copy_text(const struct MediaItem *item, uint32_t method, char *out, uint32_t cap)
{
    _Alignas(4) uint8_t ns_raw[NativeString_bytes];
    struct NativeString *ns = (struct NativeString *)ns_raw;
    const char *t = rv_item_text(item, method, ns);
    rv_copy_utf8(out, cap, t ? t : "");
    NativeString_Destroy(ns);
}

/* title/artist/album and the persistent id of the song playing, at most once a second (UI reads are frequent). */
static void read_song(void)
{
    uint32_t now = Clock_GetMicroseconds();
    if (texts_read && now - texts_at < TEXT_US)
        return;
    _Alignas(4) uint8_t item_buf[MediaItem_bytes];
    struct MediaItem *item = (struct MediaItem *)item_buf;
    void *player = rv_player_lock();
    if (!player)
        return;                              /* busy (e.g. inside a refresh): keep what we had, try next time */
    texts_read = 1;
    texts_at = now;
    have_song = 0;
    rv_player_current(player, item);
    if (rv_item_valid(item) && is_music(item)) {
        void *rec = RV_FIELD(item, MediaItem_record, void *);
        song_lo = RV_FIELD(rec, MediaRecord_persistent_id, uint32_t);
        song_hi = RV_FIELD(rec, MediaRecord_persistent_id + 4, uint32_t);
        copy_text(item, MediaItem_title_method, title, sizeof title);
        copy_text(item, MediaItem_artist_method, artist, sizeof artist);
        copy_text(item, MediaItem_display_artist_method, shown_artist, sizeof shown_artist);
        copy_text(item, MediaItem_album_method, album, sizeof album);
        have_song = 1;
    }
    MediaItem_Destroy(item);
    rv_player_unlock(player);
}

/* ---------------------------------------------------------------- the stats lines */

static char line1[64], line2[64], line3[64];
static uint32_t stats_lo, stats_hi;

static int build_lines(void)
{
    int ok = 0;
    _Alignas(4) uint8_t item_buf[MediaItem_bytes];
    struct MediaItem *item = (struct MediaItem *)item_buf;
    void *player = rv_player_lock();
    if (!player)
        return 0;
    rv_player_current(player, item);
    if (rv_item_valid(item) && is_music(item)) {
        ok = 1;
        void *rec = RV_FIELD(item, MediaItem_record, void *);
        stats_lo = RV_FIELD(rec, MediaRecord_persistent_id, uint32_t);
        stats_hi = RV_FIELD(rec, MediaRecord_persistent_id + 4, uint32_t);
        uint32_t plays = rv_item_value(item, MediaItem_play_count_method);
        uint32_t skips = rv_item_value(item, MediaItem_skip_count_method);
        uint32_t dur = rv_item_value(item, MediaItem_duration_method);
        char d[32];
        _Alignas(4) uint8_t dt[DateTime_bytes];

        /* 1: plays and listening time */
        if (!plays) {
            rv_copy_utf8(line1, sizeof line1, "Not played yet");
        } else {
            uint32_t min = (dur >> 10) * plays;          /* ms -> ~s (x1.024), no division */
            min = (min * 35u) >> 11;                     /* ~s -> min: dur * 35 / 2^21 = dur / 59918 */
            uint32_t h = 0;
            while (min >= 60u) { min -= 60u; h++; }
            if (h)
                rv_format(line1, sizeof line1, "%lu play%s" DOT "%lu h %lu min", (unsigned long)plays,
                          plays == 1 ? "" : "s", (unsigned long)h, (unsigned long)min);
            else
                rv_format(line1, sizeof line1, "%lu play%s" DOT "%lu min", (unsigned long)plays,
                          plays == 1 ? "" : "s", (unsigned long)(min ? min : 1u));
        }
        /* 2: last played */
        if (item_date(item, MediaRecord_last_played, MediaItem_last_played_method, dt)) {
            say_date(dt, d, sizeof d);
            rv_format(line2, sizeof line2, "Played %s", d);
        } else {
            rv_copy_utf8(line2, sizeof line2, plays ? "Played: no date" : "Finish it to count a play");
        }
        /* 3: added and skips */
        char sk[24];
        if (skips)
            rv_format(sk, sizeof sk, "%lu skip%s", (unsigned long)skips, skips == 1 ? "" : "s");
        else
            rv_copy_utf8(sk, sizeof sk, "0 skips");
        if (item_date(item, MediaRecord_date_added, MediaItem_date_added_method, dt)) {
            say_date(dt, d, sizeof d);
            rv_format(line3, sizeof line3, "Added %s" DOT "%s", d, sk);
        } else {
            rv_copy_utf8(line3, sizeof line3, sk);
        }
    }
    MediaItem_Destroy(item);
    rv_player_unlock(player);
    return ok;
}

/* ---------------------------------------------------------------- the lines Now Playing asks for */

static uint32_t id_title, id_artist, id_album;   /* learned property ids, 0 until seen */
static int showing;

static int property(void *model, uint32_t type, uint32_t prop, uintptr_t *out)
{
    int handled = apple(model, type, prop, out);
    if (!handled || type != Property_String || !out || !*out)
        return handled;
    const char *text = (const char *)*out;
    if (text == line1 || text == line2 || text == line3)
        return handled;
    /* 0.4.3: while the stats show, the three lines switch without asking the player anything: during Now
     * Playing's refresh the player is busy and 0.4.2 fell back to the song's own text. A song change is caught
     * by watch() on a timer instead. */
    if (showing && prop && (prop == id_title || prop == id_artist || prop == id_album)) {
        static uint32_t traced_at;
        if (Clock_GetMicroseconds() - traced_at > 2000000u) {
            traced_at = Clock_GetMicroseconds();
            trace("replaced", prop);
        }
        *out = (uintptr_t)(prop == id_title ? line1 : prop == id_artist ? line2 : line3);
        return handled;
    }
    read_song();
    if (!have_song)
        return handled;
    /* learn which property is which line, from songs whose three texts differ */
    if (title[0] && artist[0] && album[0] && strcmp(title, artist) && strcmp(title, album) &&
        strcmp(artist, album)) {
        if (!strcmp(text, title))
            id_title = prop;
        else if (!strcmp(text, artist) || !strcmp(text, shown_artist))
            id_artist = prop;
        else if (!strcmp(text, album))
            id_album = prop;
    }
    return handled;
}

static void redraw(void)
{
    if (NowPlayingModel_Instance)
        NowPlayingModel_RefreshCurrentItem(NowPlayingModel_Instance);
}

/* ---------------------------------------------------------------- showing and hiding */

static struct rv_timer *show_timer, *watch_timer;

static void hide(void);

/* Once a second while the stats show: another song (or not music any more) puts its own lines back. */
static void watch(void *arg)
{
    (void)arg;
    watch_timer = NULL;                      /* one-shot: ended by itself; armed again below */
    if (!showing)
        return;
    _Alignas(4) uint8_t item_buf[MediaItem_bytes];
    struct MediaItem *item = (struct MediaItem *)item_buf;
    void *player = rv_player_lock();
    if (!player) {
        watch_timer = core->timer_start(me, 1000, 0, watch, NULL);
        return;
    }
    int other = 1;
    rv_player_current(player, item);
    if (rv_item_valid(item) && is_music(item)) {
        void *rec = RV_FIELD(item, MediaItem_record, void *);
        other = RV_FIELD(rec, MediaRecord_persistent_id, uint32_t) != stats_lo ||
                RV_FIELD(rec, MediaRecord_persistent_id + 4, uint32_t) != stats_hi;
    }
    MediaItem_Destroy(item);
    rv_player_unlock(player);
    if (other) {
        trace("other-song", 0);
        hide();
    } else {
        watch_timer = core->timer_start(me, 1000, 0, watch, NULL);
    }
}

static void hide(void)
{
    if (!showing)
        return;
    trace("hide", 0);
    showing = 0;
    if (show_timer) {
        core->timer_stop(me, show_timer);
        show_timer = NULL;
    }
    if (watch_timer) {
        core->timer_stop(me, watch_timer);
        watch_timer = NULL;
    }
    redraw();
}

static void show_expired(void *arg)
{
    (void)arg;
    show_timer = NULL;                       /* a one-shot timer ends by itself */
    if (showing) {
        trace("expired", 0);
        hide();
    }
}

static void show(void)
{
    if (showing || !apple || !(id_title || id_artist || id_album)) {
        trace("show-skip", (uint32_t)showing | (apple ? 2u : 0u) | (id_title ? 4u : 0u));
        return;
    }
    if (!build_lines()) {
        trace("show-skip-notmusic", 0);
        return;
    }
    trace("show", 0);
    showing = 1;
    show_timer = core->timer_start(me, SHOW_MS, 0, show_expired, NULL);
    watch_timer = core->timer_start(me, 1000, 0, watch, NULL);
    redraw();
}

/* ---------------------------------------------------------------- diagnostics: actions.txt */

#ifdef SONG_STATS_DIAG
#define SEEN_MAX 64u
static char seen[SEEN_MAX][32];
static uint32_t seen_layout[SEEN_MAX], seen_count, seen_written;
#endif

static void note_action(const char *name, uint32_t layout)
{
#ifndef SONG_STATS_DIAG
    (void)name;
    (void)layout;
}
#else
    for (uint32_t i = 0; i < seen_count; i++)
        if (!strcmp(seen[i], name))
            return;
    if (seen_count == SEEN_MAX)
        return;
    rv_copy_utf8(seen[seen_count], sizeof seen[0], name);
    seen_layout[seen_count++] = layout;
}

static void write_trace(void)
{
    if (trace_total == trace_written)
        return;
    static char buf[TRACE_MAX * 42u];
    uint32_t n = 0, count = trace_total < TRACE_MAX ? trace_total : TRACE_MAX;
    uint32_t i = trace_total < TRACE_MAX ? 0u : trace_next;
    for (uint32_t k = 0; k < count; k++) {
        rv_format(buf + n, sizeof buf - n, "%s\n", trace_line[i]);
        n += (uint32_t)strlen(buf + n);
        i = i + 1u == TRACE_MAX ? 0u : i + 1u;
    }
    core->file_delete(me, "trace.txt");
    struct rv_file *f = NULL;
    if (core->file_open(me, "trace.txt", RV_FILE_WRITE, &f) == RV_OK && f) {
        if (core->file_write(me, f, buf, n) == RV_OK)
            trace_written = trace_total;
        core->file_close(me, f);
    }
}

static void write_seen(void *arg)
{
    (void)arg;
    write_trace();
    if (seen_count == seen_written)
        return;
    static char buf[SEEN_MAX * 48u];
    uint32_t n = 0;
    for (uint32_t i = 0; i < seen_count; i++) {
        rv_format(buf + n, sizeof buf - n, "%s %08lx\n", seen[i], (unsigned long)seen_layout[i]);
        n += (uint32_t)strlen(buf + n);
    }
    rv_format(buf + n, sizeof buf - n, "ids %lx %lx %lx\n", (unsigned long)id_title, (unsigned long)id_artist,
              (unsigned long)id_album);
    n += (uint32_t)strlen(buf + n);
    core->file_delete(me, "actions.txt");
    struct rv_file *f = NULL;
    if (core->file_open(me, "actions.txt", RV_FILE_WRITE, &f) == RV_OK && f) {
        if (core->file_write(me, f, buf, n) == RV_OK)
            seen_written = seen_count;
        core->file_close(me, f);
    }
}
#endif

/* ---------------------------------------------------------------- the center presses */

static uint32_t normal_layout;               /* the layout word of the normal view, 0 until seen */
static int after_last_page;                  /* the cycle went past Shuffle: show once back on the normal view */
static const char *last_name;
static uint32_t last_at;
static int last_swallowed;

static int starts_with(const char *s, const char *prefix)
{
    while (*prefix)
        if (*s++ != *prefix++)
            return 0;
    return 1;
}

/* Before Apple handles the action: 1 to use the press up here (Apple doesn't see it). */
static int before(const char *action, uint32_t layout, int *same)
{
    uint32_t now = Clock_GetMicroseconds();
    *same = action == last_name && now - last_at < SAME_PRESS_US;
    last_name = action;
    last_at = now;
    if (*same)
        return last_swallowed;
    last_swallowed = 0;
    if (!strcmp(action, "HandleSelectProgress")) {
        normal_layout = layout;
        after_last_page = 0;
        if (showing) {                       /* center on the stats: back to the song's lines, nothing else */
            hide();
            last_swallowed = 1;
            return 1;
        }
        return 0;
    }
    if (showing && (starts_with(action, "HandleSelect") || !strcmp(action, "HandleMenuKey") ||
                    !strcmp(action, "NextTrack") || !strcmp(action, "PrevTrack")))
        hide();
    return 0;
}

/* After Apple handled it. `was`: the layout word before. */
static void after(const char *action, uint32_t was, uint32_t layout)
{
    (void)was;
    if (!strcmp(action, "HandleSelectShuffleSlider")) {   /* 0.4.2: right away, whatever the layout word says */
        trace("after-shuffle", layout);
        after_last_page = 0;
        show();
    }
}

static uint32_t dispatch(uint32_t controller, uint32_t name, uint32_t argument, const void *next, const char *via)
{
    const char *action = (const char *)name;
    /* 0.4.4: argument 0xDEADBEEF is a query, not a press: when a layout loads, Now Playing asks about every
     * action in its event table in one burst ("HandleMenuKey", "NextTrack", "HandleSelectProgress"...), and
     * NowPlaying_DispatchAction answers those without acting. 0.4.2/0.4.3 took that burst for Menu and hid the
     * stats 90 ms after showing them. */
    if (!action || !controller || argument == QUERY_ARGUMENT)
        return core->hook_next(next, controller, name, argument, 0, 0, 0);
    uint32_t was = RV_FIELD(controller, NowPlayingController_layout, uint32_t);
    char tagged[32];
    rv_format(tagged, sizeof tagged, "%s%s", via, action);
    note_action(tagged, was);
    if (strcmp(action, "HandleWheelProgress") && strcmp(action, "HandleWheelScrub") &&
        strcmp(action, "HandleWheelRating") && strcmp(action, "HandleWheelShuffleSlider") &&
        !starts_with(action, "Rv") && !starts_with(action, "HandleAudiobook") && !starts_with(action, "HandleView"))
        trace(tagged, was);
    int same;
    if (before(action, was, &same)) {
        trace("swallowed", 0);
        return 1;
    }
    uint32_t r = core->hook_next(next, controller, name, argument, 0, 0, 0);
    if (!same)
        after(action, was, RV_FIELD(controller, NowPlayingController_layout, uint32_t));
    return r;
}

static uint32_t on_action(uint32_t controller, uint32_t name, uint32_t argument, const void *next)
{
    return dispatch(controller, name, argument, next, "s:");
}

static uint32_t on_np_action(uint32_t controller, uint32_t name, uint32_t argument, const void *next)
{
    return dispatch(controller, name, argument, next, "v:");
}

static const struct rv_hook hooks[] = {
    RV_HOOK_FILTER(RV_SITE_NowPlaying_Action_slot, on_action),
    RV_HOOK_FILTER(RV_SITE_NowPlaying_SecondaryAction_slot, on_np_action),
};

static void unload(void)
{
    showing = 0;
    show_timer = watch_timer = NULL;         /* the core stops a module's timers before it unloads */
    volatile uint32_t *slot = (volatile uint32_t *)NP_PROPERTY_SLOT;
    if (apple && *slot == (uint32_t)(uintptr_t)property)
        *slot = (uint32_t)(uintptr_t)apple;
    apple = NULL;
}

static const struct rv_descriptor extension = {
    .size = sizeof extension,
    .unload = unload,
    RV_HOOKS(hooks),
};

const struct rv_descriptor *rv_module_entry(const struct rv_api *api, rv_extension_handle handle)
{
    core = api;
    me = handle;
    showing = after_last_page = 0;
    show_timer = watch_timer = NULL;
    normal_layout = 0;
    id_title = id_artist = id_album = 0;
    texts_read = have_song = 0;
    last_name = NULL;
#ifdef SONG_STATS_DIAG
    seen_count = seen_written = 0;
#endif
    apple = NULL;
    volatile uint32_t *slot = (volatile uint32_t *)NP_PROPERTY_SLOT;
    if (*slot == NP_GET_PROPERTY) {          /* Apple's function, nobody else's: take the slot */
        apple = (property_fn)(uintptr_t)NP_GET_PROPERTY;
        *slot = (uint32_t)(uintptr_t)property;
        note_action("(loaded 0.4.6)", 0);
    } else {
        note_action("(loaded 0.4.6, no slot)", *slot);
    }
#ifdef SONG_STATS_DIAG
    trace_next = trace_total = trace_written = 0;
    api->timer_start(handle, 10000, 1, write_seen, NULL);
#endif
    return &extension;
}
