/* SPDX-License-Identifier: GPL-3.0-only
 * Subtitle Language: which subtitle track plays when a video has several.
 *
 * How Apple's player picks one: the MP4 reader holds a wanted language, which iTunes stores in the library, and plays
 * the track with that language. With none stored (-1, what most libraries have) it plays the head of its track list,
 * and as each track is put in front of the others, that is the last subtitle track in the file. A language no track
 * has means no subtitles at all.
 *
 * So once a file's tracks are read, and before one is picked, this puts the chosen language in the reader's wanted
 * language, but only when the file has a track in it. Everything after that (loading, seeking, drawing, Apple's
 * Subtitles on/off setting) is Apple's own code. A change counts from the next video opened. */

#include "osos-2.0.5.h"
#include "rv_api.h"
#include "rv_sites.h"
#include "rv_ui.h"

static const struct rv_api *api;

#define KEY_LANGUAGE 1

/* The MP4 reader and its subtitle tracks. A track's language is the file's own: ISO 639-2, five bits a letter. */
#define READER_TEXT_TRACKS 0x1b0u
#define READER_TEXT_LANGUAGE 0x2bau
#define TRACK_NEXT 0x0u
#define TRACK_LANGUAGE 0x4u
#define TRACKS_MAX 64u                  /* a damaged list ends here */

#define ISO(a, b, c) (uint16_t)(((a) - 0x60) << 10 | ((b) - 0x60) << 5 | ((c) - 0x60))

/* 0 is Apple's choice. The code after a comma is another one files use for the same language. */
static const char *const labels[] = {
    "Automatic", "Chinese", "Czech", "Danish", "Dutch", "English", "Finnish", "French", "German", "Greek",
    "Hungarian", "Italian", "Japanese", "Korean", "Norwegian", "Polish", "Portuguese", "Romanian", "Russian",
    "Spanish", "Swedish", "Turkish", "Ukrainian",
};
static const uint16_t codes[][2] = {
    {0, 0},
    {ISO('z', 'h', 'o'), ISO('c', 'h', 'i')},
    {ISO('c', 'e', 's'), ISO('c', 'z', 'e')},
    {ISO('d', 'a', 'n'), 0},
    {ISO('n', 'l', 'd'), ISO('d', 'u', 't')},
    {ISO('e', 'n', 'g'), 0},
    {ISO('f', 'i', 'n'), 0},
    {ISO('f', 'r', 'a'), ISO('f', 'r', 'e')},
    {ISO('d', 'e', 'u'), ISO('g', 'e', 'r')},
    {ISO('e', 'l', 'l'), ISO('g', 'r', 'e')},
    {ISO('h', 'u', 'n'), 0},
    {ISO('i', 't', 'a'), 0},
    {ISO('j', 'p', 'n'), 0},
    {ISO('k', 'o', 'r'), 0},
    {ISO('n', 'o', 'r'), ISO('n', 'o', 'b')},
    {ISO('p', 'o', 'l'), 0},
    {ISO('p', 'o', 'r'), ISO('p', 'o', 'b')},
    {ISO('r', 'o', 'n'), ISO('r', 'u', 'm')},
    {ISO('r', 'u', 's'), 0},
    {ISO('s', 'p', 'a'), 0},
    {ISO('s', 'w', 'e'), 0},
    {ISO('t', 'u', 'r'), 0},
    {ISO('u', 'k', 'r'), 0},
};
_Static_assert(RV_COUNT(labels) == RV_COUNT(codes), "a code for every label");

static rv_extension_handle self;
static volatile uint8_t chosen;         /* the setting; read on the player's task */

static int has_track(const void *track, uint16_t language)
{
    for (uint32_t n = 0; track && n < TRACKS_MAX; n++) {
        if (RV_FIELD(track, TRACK_LANGUAGE, uint16_t) == language)
            return 1;
        track = RV_FIELD(track, TRACK_NEXT, const void *);
    }
    return 0;
}

static uint32_t on_tracks_read(uintptr_t reader, const void *next)
{
    const uint16_t *code = codes[chosen];
    const void *tracks = RV_FIELD(reader, READER_TEXT_TRACKS, const void *);
    for (uint32_t i = 0; i < 2 && code[i]; i++) {
        if (has_track(tracks, code[i])) {
            RV_FIELD(reader, READER_TEXT_LANGUAGE, uint16_t) = code[i];
            break;
        }
    }
    return api->hook_next(next, reader, 0, 0, 0, 0, 0);
}

static void setting_changed(uint16_t key)
{
    (void)key;
    int32_t value = api->setting_int(self, KEY_LANGUAGE);
    chosen = value > 0 && value < (int32_t)RV_COUNT(codes) ? (uint8_t)value : 0;
}

static const struct rv_setting settings[] = {
    RV_SETTING_CHOICE(KEY_LANGUAGE, "Subtitle Language", 0, labels),
};

/* Videos > Subtitles, after Settings: the half-width list leaves no room for a longer name beside the value. */
static const struct rv_menu_entry entries[] = {
    RV_MENU_ENTRY(RV_MENU_VIDEOS, 0, RV_ROW_SETTING("Subtitles", KEY_LANGUAGE)),
};

static const struct rv_hook hooks[] = {
    RV_HOOK_FILTER(RV_RAW_SITE(0), on_tracks_read),
};

static const struct rv_descriptor extension = {
    .size = sizeof extension,
    .setting_changed = setting_changed,
    RV_HOOKS(hooks),
    RV_SETTINGS(settings),
    RV_ENTRIES(entries),
};

const struct rv_descriptor *rv_module_entry(const struct rv_api *core, rv_extension_handle handle)
{
    api = core;
    self = handle;
    return &extension;
}
