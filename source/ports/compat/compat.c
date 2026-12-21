/* SPDX-License-Identifier: GPL-3.0-only */
/* The RevisionOS entry point of a ported RepriseOS extension: keeps the core's
 * api table for reprise_compat.h, then enters the extension's own entry. */
#include "rv_api.h"

const struct rv_api *rv_compat_api;
const struct rv_gfx *rv_compat_gfx;
const struct rv_descriptor *rv_module_entry_reprise(rv_extension_handle handle);

const struct rv_descriptor *rv_module_entry(const struct rv_api *core, rv_extension_handle handle)
{
    rv_compat_api = core;
    return rv_module_entry_reprise(handle);
}
