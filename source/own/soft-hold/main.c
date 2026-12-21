/* SPDX-License-Identifier: GPL-3.0-only
 * Software Hold: holding Play/Pause locks the click wheel and its buttons; holding it again unlocks. Meant for a
 * 6.5G whose Hold switch is broken. Apple's "hold Play/Pause to turn off" is gone while this is on.
 *
 * How: PowerController_FilterEvent sees every input event before the screens do, and an event it returns 1 for
 * is swallowed (that is how the press that wakes a dark screen does nothing else). Apple's own hold state is not
 * used: with it set, Input_HandleButton drops every press, so nothing could unlock again.
 *   - Play/Pause held (event "press and hold"): toggle the lock, and swallow the rest of that press (its repeats,
 *     long hold and release), so it neither pauses nor turns the iPod off.
 *   - While locked: every click-wheel press and wheel turn is swallowed after Apple's filter has had it (so the
 *     screen still lights up), and a short "Locked" screen shows. Remote and headphone buttons still work.
 *   - In disk mode, while it is being entered, and for SETTLE_MS after leaving it (when Apple pops every screen
 *     back to the main menu), nothing is toggled or shown: pushing our screen then crashed the iPod (0.1.0). */

#include "osos-2.0.5.h"
#include "rv_api.h"
#include "rv_canvas.h"
#include "rv_sites.h"
#include "rv_ui.h"

static const struct rv_api *api;
static rv_extension_handle self;

static uint8_t locked;       /* the lock is on */
static uint8_t eating_play;  /* the rest of the Play/Pause press that toggled the lock is swallowed */
static uint8_t shown;        /* our screen is open */
static uint8_t message;      /* 1 "Locked", 0 "Unlocked" */
static uint8_t pending;      /* a show is waiting for its timer (one at a time, however fast the wheel turns) */
static struct rv_timer *hide_timer;
static uint8_t settling;     /* just left disk mode: the screens are being rebuilt */

#define SHOW_MS 1500u
#define SETTLE_MS 3000u

/* Disk mode, entering it, or just out of it (RevisionOS's storage.c checks the same two App flags). */
static int disk_busy(void)
{
    return settling || (App && (RV_FIELD(App, App_in_disk_mode, uint8_t) ||
                                RV_FIELD(App, App_disk_mode_requested, uint8_t)));
}

static void hide(void *arg)
{
    (void)arg;
    hide_timer = NULL;
    if (shown) {
        shown = 0;
        if (!disk_busy())
            api->ui_pop(self);          /* closes only our own screen */
    }
}

static void show(void *arg)
{
    (void)arg;
    pending = 0;
    if (disk_busy())
        return;
    if (hide_timer) {
        api->timer_stop(self, hide_timer);
        hide_timer = NULL;
    }
    if (!shown) {
        if (api->ui_push(self, "lock", NULL) != RV_OK)
            return;
        shown = 1;
    } else {
        api->ui_invalidate(self);
    }
    hide_timer = api->timer_start(self, message ? SHOW_MS : SHOW_MS / 2, 0, hide, NULL);
}

/* Screens are not pushed from inside the event filter: a 1 ms timer runs it right after, on the UI task. */
static void show_later(uint8_t what)
{
    message = what;
    if (!pending && api->timer_start(self, 1, 0, show, NULL))
        pending = 1;
}

static void draw(const struct rv_context *ctx, const struct rv_gfx *g, int width, int height)
{
    (void)ctx;
    struct rv_canvas c;
    rv_canvas_begin(&c, g, width, height);
    int mid = c.height / 2;
    rv_canvas_text(&c, 0, mid - 34, c.width, 36, message ? "Locked" : "Unlocked", 1, RV_ALIGN_CENTER,
                   RV_CANVAS_TEXT);
    rv_canvas_text(&c, 0, mid + 6, c.width, 22,
                   message ? "Hold Play/Pause to unlock" : "Hold Play/Pause to lock again", 0, RV_ALIGN_CENTER,
                   RV_CANVAS_MUTED);
}

static int input(const struct rv_context *ctx, const struct rv_input *in)
{
    (void)ctx;
    (void)in;
    return 0;            /* locked: the filter has already swallowed the wheel; else Menu closes it as usual */
}

static void closed(const struct rv_context *ctx)
{
    (void)ctx;
    shown = 0;           /* also when the system closed it (Menu on "Unlocked") */
    if (hide_timer) {
        api->timer_stop(self, hide_timer);
        hide_timer = NULL;
    }
}

static int is_wheel_key(uint32_t key)
{
    return key == UIKey_Play || key == UIKey_Previous || key == UIKey_Next || key == UIKey_Menu ||
           key == UIKey_Center || key == UIKey_UpArrow || key == UIKey_DownArrow;
}

static int is_button_kind(uint32_t kind)
{
    return kind >= InputEvent_ButtonDown && kind <= InputEvent_ButtonUp;     /* 6..13: down .. up */
}

static uint32_t on_filter_event(uintptr_t controller, uintptr_t event, const void *next)
{
    if (!event || disk_busy()) {
        eating_play = 0;
        return api->hook_next(next, controller, event, 0, 0, 0, 0);
    }
    uint32_t kind = RV_FIELD((const void *)event, InputEvent_kind, uint32_t);
    uint32_t key = (RV_FIELD((const void *)event, InputEvent_key, uint32_t) >> 16) & 0xffu;
    int button = is_button_kind(kind);

    if (button && key == UIKey_Play) {
        if (eating_play) {                                    /* the rest of the toggling press */
            if (kind == InputEvent_ButtonDown) {
                eating_play = 0;                              /* its release was lost: a new press */
            } else {
                if (kind == InputEvent_ButtonUp)
                    eating_play = 0;
                return 1;
            }
        }
        if (kind == InputEvent_ButtonPressAndHold) {
            api->hook_next(next, controller, event, 0, 0, 0, 0);   /* lights the screen */
            locked = !locked;
            eating_play = 1;
            show_later(locked);
            return 1;
        }
    }
    if (!locked)
        return api->hook_next(next, controller, event, 0, 0, 0, 0);

    if ((button && is_wheel_key(key)) || kind == InputEvent_Wheel) {
        api->hook_next(next, controller, event, 0, 0, 0, 0);       /* Apple's filter: backlight, wake */
        if (kind == InputEvent_ButtonDown || kind == InputEvent_Wheel)
            show_later(1);
        return 1;
    }
    return api->hook_next(next, controller, event, 0, 0, 0, 0);
}

static void settled(void *arg)
{
    (void)arg;
    settling = 0;
}

/* Leaving disk mode: Apple is about to pop every screen back to the main menu. Ours goes with them. */
static uint32_t on_disk_mode_exit(const void *next)
{
    settling = 1;
    shown = 0;
    pending = 0;
    if (hide_timer) {
        api->timer_stop(self, hide_timer);
        hide_timer = NULL;
    }
    if (!api->timer_start(self, SETTLE_MS, 0, settled, NULL))
        settling = 0;
    return api->hook_next(next, 0, 0, 0, 0, 0, 0);
}

static void on_unload(void)
{
    locked = 0;
    eating_play = 0;
    pending = 0;
    shown = 0;
    settling = 0;
    hide_timer = NULL;          /* the core stops a module's timers before it unloads */
}

static const struct rv_hook hooks[] = {
    RV_HOOK_FILTER(RV_SITE_PowerController_FilterEvent_entry, on_filter_event),
    RV_HOOK_FILTER(RV_SITE_DiskModeExit_PopToMainScreen_call, on_disk_mode_exit),
};

static const struct rv_screen screens[] = {
    RV_SCREEN_CANVAS("lock", "Hold", draw, input, .closed = closed),
};

static const struct rv_descriptor extension = {
    .size = sizeof extension,
    .unload = on_unload,
    RV_HOOKS(hooks),
    RV_SCREENS(screens),
};

const struct rv_descriptor *rv_module_entry(const struct rv_api *core, rv_extension_handle handle)
{
    api = core;
    self = handle;
    return &extension;
}
