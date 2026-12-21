/* SPDX-License-Identifier: GPL-3.0-only */
/* Battery Stats: Settings > Battery, a page about the battery:
 *     73%                       On battery
 *     About 9 h left            at 3.1% per hour of use
 *     Unplugged 5 h 20 min ago  used 18%, awake 2 h 10 min
 *     Last full charge          21 Dec, 14:05
 *
 * Read once a minute: the charge as RevisionOS's Battery Percentage reads it (Apple's Battery_ReadRawAdc mapped
 * through Battery_AdcTable, the average of three reads), whether the iPod is on external power
 * (GameSystem_IsExternalPowerConnected) and whether it is charging or charged (Battery_GetChargingState: 1
 * charging, 3 charged). The drain counts only the minutes the iPod is awake on battery (asleep it barely uses
 * any), from the charge when it was unplugged down to the lowest seen since. Kept in state.bin in the data folder
 * so a restart doesn't lose it. */

#include "osos-2.0.5.h"
#include "rv_api.h"
#include "rv_libc.h"
#include "rv_menus.h"
#include "rv_ui.h"
#include <stddef.h>
#include <stdint.h>

#define TICK_MS 60000u
#define SAVE_EVERY 10u            /* minutes on battery between writes */
#define FILE_NAME "state.bin"
#define MAGIC 0x31545342u         /* "BST1" */

struct state {
    uint32_t magic;
    uint32_t unplug_at;           /* wall-clock minute it was unplugged, 0 = not known */
    uint32_t unplug_pct;
    uint32_t low_pct;             /* lowest charge since unplugged */
    uint32_t awake_min;           /* minutes awake on battery since unplugged */
    uint32_t full_at;             /* wall-clock minute it was last seen charged, 0 = not seen */
};

static const struct rv_api *api;
static rv_extension_handle self;
static struct state st;
static uint8_t loaded, on_power, charging, charged, power_known;
static uint32_t pct, unsaved;

static const char *const months[] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun",
                                     "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};

/* ---------------------------------------------------------------- reading */

static uint32_t adc_to_percent(uint32_t raw)   /* RevisionOS battery-percentage's battery_pct.h */
{
    const uint16_t *table = Battery_AdcTable;
    if (raw <= table[0])
        return 0u;
    if (raw >= table[14])
        return 100u;
    for (uint32_t i = 0; i < 14u; i++) {
        uint32_t lo = table[i], hi = table[i + 1u];
        if (raw < hi) {
            uint32_t span = hi > lo ? hi - lo : 1u;
            uint32_t frac = ((raw - lo) * 100u + span / 2u) / span;
            uint32_t p = (i * 100u + frac + 7u) / 14u;
            return p > 100u ? 100u : p;
        }
    }
    return 100u;
}

static int32_t day_number(uint32_t y, uint32_t m, uint32_t d)
{
    if (m <= 2) {
        y--;
        m += 12;
    }
    return (int32_t)(365u * y + y / 4u - y / 100u + y / 400u + (153u * (m - 3u) + 2u) / 5u + d);
}

static uint32_t now_minute(void)
{
    _Alignas(4) uint8_t dt[DateTime_bytes] = {0};
    RTC_ReadDateTime((struct DateTime *)dt);
    uint32_t y = RV_FIELD(dt, DateTime_year, uint16_t);
    if (y < 2000 || dt[DateTime_month] < 1 || dt[DateTime_month] > 12)
        return 0;
    return (uint32_t)day_number(y, dt[DateTime_month], dt[DateTime_day]) * 1440u + dt[DateTime_hour] * 60u +
           dt[DateTime_minute];
}

static void load(void)
{
    loaded = 1;
    memset(&st, 0, sizeof st);
    struct rv_file *f = NULL;
    if (api->file_open(self, FILE_NAME, RV_FILE_READ, &f) != RV_OK || !f)
        return;
    uint32_t got = 0;
    if (api->file_read(self, f, &st, sizeof st, &got) != RV_OK || got != sizeof st || st.magic != MAGIC)
        memset(&st, 0, sizeof st);
    api->file_close(self, f);
}

static void save(void)
{
    st.magic = MAGIC;
    api->file_delete(self, FILE_NAME);
    struct rv_file *f = NULL;
    if (api->file_open(self, FILE_NAME, RV_FILE_WRITE, &f) == RV_OK && f) {
        api->file_write(self, f, &st, sizeof st);
        api->file_close(self, f);
    }
    unsaved = 0;
}

/* One reading. `counted`: a timer minute (adds to the awake time), not a look from the page. */
static void sample(int counted)
{
    if (!loaded)
        load();
    uint32_t sum = 0, n = 0;
    for (int i = 0; i < 3; i++) {
        uint32_t raw = 0;
        if (Battery_ReadRawAdc(&raw) == 0 && raw <= 1023u) {
            sum += adc_to_percent(raw);
            n++;
        }
    }
    int chg = Battery_GetChargingState();
    uint8_t power = GameSystem_IsExternalPowerConnected() != 0 || chg == 1 || chg == 3;
    charging = chg == 1;
    charged = chg == 3;
    if (n)
        pct = (sum + n / 2u) / n;
    if (charged && pct >= 98u)
        pct = 100u;
    uint32_t now = now_minute();
    int changed = 0;
    if (charged && now && (!st.full_at || now - st.full_at >= 10u)) {
        st.full_at = now;
        changed = 1;
    }
    if (power_known && on_power && !power && n) {   /* just unplugged */
        st.unplug_at = now;
        st.unplug_pct = st.low_pct = pct;
        st.awake_min = 0;
        changed = 1;
    } else if (!power && n) {
        if (!st.unplug_at) {                        /* first look after installing: start from here */
            st.unplug_at = now;
            st.unplug_pct = st.low_pct = pct;
            changed = 1;
        }
        if (pct < st.low_pct) {
            st.low_pct = pct;
            changed = 1;
        }
        if (counted) {
            st.awake_min++;
            unsaved++;
        }
    }
    on_power = power;
    power_known = 1;
    if (changed || unsaved >= SAVE_EVERY)
        save();
}

static void tick(void *arg)
{
    (void)arg;
    sample(1);
}

/* ---------------------------------------------------------------- the page */

static char text[4][32], detail[4][48];

static void say_span(char *out, uint32_t cap, uint32_t min)
{
    if (min >= 2u * 1440u)
        rv_format(out, cap, "%lu days", (unsigned long)(min / 1440u));
    else if (min >= 60u)
        rv_format(out, cap, "%lu h %lu min", (unsigned long)(min / 60u), (unsigned long)(min % 60u));
    else
        rv_format(out, cap, "%lu min", (unsigned long)min);
}

static void say_when(char *out, uint32_t cap, uint32_t minute)
{
    /* minute -> civil date (inverse of day_number) */
    uint32_t days = minute / 1440u, hm = minute % 1440u;
    uint32_t y = (10000u * days + 14780u) / 3652425u;
    int32_t ddd = (int32_t)days - (int32_t)(365u * y + y / 4u - y / 100u + y / 400u);
    if (ddd < 0) {
        y--;
        ddd = (int32_t)days - (int32_t)(365u * y + y / 4u - y / 100u + y / 400u);
    }
    uint32_t mi = (100u * (uint32_t)ddd + 52u) / 3060u;
    uint32_t mm = (mi + 2u) % 12u + 1u;
    uint32_t dd = (uint32_t)ddd - (mi * 306u + 5u) / 10u + 1u;
    rv_format(out, cap, "%lu %s, %02lu:%02lu", (unsigned long)dd, months[mm - 1u], (unsigned long)(hm / 60u),
              (unsigned long)(hm % 60u));
}

static void build(void)
{
    uint32_t now = now_minute();
    rv_format(text[0], sizeof text[0], "%lu%%", (unsigned long)pct);
    rv_copy_utf8(detail[0], sizeof detail[0],
                 charged ? "Charged" : charging ? "Charging" : on_power ? "Plugged in" : "On battery");

    uint32_t used = st.unplug_pct > st.low_pct ? st.unplug_pct - st.low_pct : 0u;
    if (on_power) {
        rv_copy_utf8(text[1], sizeof text[1], "Time left");
        rv_copy_utf8(detail[1], sizeof detail[1], "Shown once it's unplugged");
    } else if (st.awake_min >= 15u && used >= 2u) {
        /* per hour of use, in tenths: used * 600 / awake minutes */
        uint32_t tenths = used * 600u / st.awake_min;
        uint32_t left_min = tenths ? pct * 600u / tenths : 0u;
        char span[24];
        say_span(span, sizeof span, left_min);
        rv_format(text[1], sizeof text[1], "About %s left", span);
        rv_format(detail[1], sizeof detail[1], "at %lu.%lu%% per hour of use", (unsigned long)(tenths / 10u),
                  (unsigned long)(tenths % 10u));
    } else {
        rv_copy_utf8(text[1], sizeof text[1], "Time left");
        rv_copy_utf8(detail[1], sizeof detail[1], "Use it a little longer to estimate");
    }

    if (!on_power && st.unplug_at && now >= st.unplug_at) {
        char ago[24], awake[24];
        say_span(ago, sizeof ago, now - st.unplug_at);
        say_span(awake, sizeof awake, st.awake_min);
        rv_format(text[2], sizeof text[2], "Unplugged %s ago", ago);
        rv_format(detail[2], sizeof detail[2], "used %lu%%, awake %s", (unsigned long)used, awake);
    } else if (!on_power) {
        rv_copy_utf8(text[2], sizeof text[2], "Since unplugged");
        rv_format(detail[2], sizeof detail[2], "used %lu%%", (unsigned long)used);
    } else {
        rv_copy_utf8(text[2], sizeof text[2], "Last time on battery");
        if (st.awake_min)
            {
                char awake[24];
                say_span(awake, sizeof awake, st.awake_min);
                rv_format(detail[2], sizeof detail[2], "used %lu%% in %s awake", (unsigned long)used, awake);
            }
        else
            rv_copy_utf8(detail[2], sizeof detail[2], "Nothing yet");
    }

    rv_copy_utf8(text[3], sizeof text[3], "Last full charge");
    if (st.full_at)
        say_when(detail[3], sizeof detail[3], st.full_at);
    else
        rv_copy_utf8(detail[3], sizeof detail[3], "Not seen yet");
}

static void open_page(const struct rv_context *ctx)
{
    (void)ctx;
    sample(0);
    build();
    api->ui_push(self, "battery", NULL);
}

static uint32_t page_rows(const struct rv_context *ctx)
{
    (void)ctx;
    return 4u;
}

static const char *page_row(const struct rv_context *ctx, uint32_t index, const char **d)
{
    (void)ctx;
    if (index > 3u)
        index = 3u;
    *d = detail[index];
    return text[index];
}

static int page_select(const struct rv_context *ctx, uint32_t index)
{
    (void)ctx;
    (void)index;
    return 0;
}

static const struct rv_screen screens[] = {
    RV_SCREEN_DYNAMIC_LIST("battery", "Battery", page_rows, page_row, page_select,
                           .dynamic.detail = RV_DETAIL_BELOW),
};

static const struct rv_menu_entry entries[] = {
    RV_MENU_ENTRY(RV_MENU_SETTINGS, RV_SETTINGS_ABOUT, RV_ROW_ACTION("Battery", open_page),
                  .caption = "Charge, time left and drain"),
};

static void unload(void)
{
    if (unsaved)
        save();
    loaded = 0;
}

static const struct rv_descriptor extension = {
    .size = sizeof extension,
    .unload = unload,
    RV_SCREENS(screens),
    RV_ENTRIES(entries),
};

const struct rv_descriptor *rv_module_entry(const struct rv_api *core, rv_extension_handle handle)
{
    api = core;
    self = handle;
    loaded = power_known = 0;
    unsaved = 0;
    api->timer_start(self, TICK_MS, 1, tick, NULL);
    return &extension;
}
