/* SPDX-License-Identifier: GPL-3.0-only */
/* No Standby Clock: during playback Apple's PowerController moves, a couple of minutes after the backlight goes
 * off, to its "standby clock" state, which pushes the big clock screen (NowPlaying_Idle) over Now Playing. This
 * skips that push, so the screen keeps what it showed (normally Now Playing), unlit. Everything else (backlight,
 * sleep when paused, Hold, waking with a button) stays Apple's.
 *
 * Skipping the entry is what the Hold Standby Clock extension already does when a clock is up; whether waking
 * from the skipped state is always clean is checked on the iPod: if anything misbehaves, turn this extension off
 * in Settings > Extensions. */

#include <stddef.h>
#include <stdint.h>

#include "osos-2.0.5.h"
#include "rv_api.h"
#include "rv_sites.h"
#include "rv_ui.h"

static const struct rv_api *api;

static uint32_t on_enter_standby_clock(uintptr_t controller, const void *next)
{
    (void)controller;
    (void)next;
    return 0;                  /* no clock: stay on the current screen */
}

static const struct rv_hook hooks[] = {
    RV_HOOK_FILTER(RV_SITE_PowerController_EnterStandbyClock_entry, on_enter_standby_clock),
};

static const struct rv_descriptor extension = {
    .size = sizeof extension,
    RV_HOOKS(hooks),
};

const struct rv_descriptor *rv_module_entry(const struct rv_api *core, rv_extension_handle handle)
{
    (void)handle;
    api = core;
    return &extension;
}
