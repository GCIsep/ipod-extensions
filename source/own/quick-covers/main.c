/* SPDX-License-Identifier: GPL-3.0-only */
/* Quick Covers: a jump inside a file that lies in many pieces costs Apple's firmware about pieces * pieces / 2 looks at
 * the list of pieces (0x082a82bc: one step per piece, each step searching from the start). Cover Flow makes such a jump
 * for nearly every cover, and iTunes and sync tools leave the cover files in thousands of pieces. The same jump here
 * walks the list once (walk.h). Everything around it stays Apple's, and it runs under the disk's own lock, as before;
 * switching it on and off takes that lock too. */
#include "osos-2.0.5.h"
#include "rv_api.h"
#include "rv_libc.h"
#include "rv_menus.h"
#include "rv_ui.h"
#include "walk.h"

#define ARM_CODE __attribute__((noinline, used, target("arm"), optimize("O2")))
#define FatFile ((uint32_t **(*)(int, int))0x082d7850u)            /* an open file by number, 0 when there is none */
#define DiskLock ((void (*)(uint32_t))0x082ce368u)
#define DiskUnlock ((void (*)(uint32_t))0x082ce388u)
#define FILES 64
#define DISK_NUMBER 0x78u                                           /* in the disk object */
#define FORK_DATA 0x64617461u
#define COVER (128u * 128u * 2u)

static const struct rv_api *api;
static rv_extension_handle self;
static const char *state = "Off";
static int on, disk = -1;
static volatile uint32_t passed;                                    /* the most pieces one jump went over */

#ifdef CHECK                                                        /* test build: compare every jump with Apple's loop */
static struct { uint32_t magic[2], jumps, wrong, most; } check = {{0x564f4351u, 0x51434f56u}, 0, 0, 0};
ARM_CODE static uint32_t apple_step(const struct piece *t, uint32_t c, uint32_t *next, uint32_t want)
{
    for (; t->count; t++) {
        if (t->start > c || t->start + t->count <= c)
            continue;
        uint32_t here = t->count - (c - t->start);
        *next = want < here ? c + want : t[1].count ? t[1].start : t->start + t->count - 1u;
        return here > want ? want : here;
    }
    return 0;
}
#endif

ARM_CODE static uint32_t quick_walk(const struct piece *pieces, uint32_t *cluster, uint32_t left)
{
    uint32_t n = 0;
#ifdef CHECK
    uint32_t at = *cluster, togo = left, got;
    while (togo && (got = apple_step(pieces, at, &at, togo)))
        togo -= got;
#endif
    left = walk(pieces, cluster, left, &n);
#ifdef CHECK
    check.jumps++;
    if (left != togo || (!togo && *cluster != at))
        check.wrong++;
    if (n > check.most)
        check.most = n;
#endif
    if (n > passed)
        passed = n;
    return left;
}

/* In place of the head of Apple's loop: r4 the file, r6 clusters still to go (not 0), [sp, #8] the cluster it is on.
 * Without a list of pieces, or on a cluster outside it, Apple's own step does the work as before. */
extern const uint32_t stub_jump[];
__asm__(
    ".section .text.stubs,\"ax\",%progbits\n .arm\n .balign 4\n"
    "stub_jump:\n"
    " ldr r0, [r4, #0x20]\n cmp r0, #0\n beq 1f\n"
    " add r1, sp, #8\n mov r2, r6\n bl quick_walk\n movs r6, r0\n ldreq pc, =0x082a82f8\n"
    "1: ldr r2, [sp, #8]\n add r3, sp, #8\n ldr pc, =0x082a82c4\n"
    " .ltorg\n .previous\n");

#define PLACE 0x082a82bcu
static const uint32_t apple[2] = {0xe59d2008u, 0xe28d3008u};        /* ldr r2, [sp, #8]; add r3, sp, #8 */

/* The two words, through the uncached view if the normal one is read-only (as RevisionOS does it). */
ARM_CODE static volatile uint32_t *view(uint32_t at)
{
    uint32_t table;
    __asm__ volatile("mrc p15, 0, %0, c2, c0, 0" : "=r"(table));
    uint32_t rights = ((volatile uint32_t *)(uintptr_t)(table & ~0x3fffu))[0x08000000u >> 20] & 0xc00u;
    return (volatile uint32_t *)(uintptr_t)(rights ? at : at | DRAM_UNCACHED_ALIAS);
}

ARM_CODE static void write_place(uint32_t a, uint32_t b)
{
    uint32_t cpsr;
    volatile uint32_t *to = view(PLACE);
    __asm__ volatile("mrs %0, cpsr\n orr r12, %0, #0xc0\n msr cpsr_c, r12" : "=r"(cpsr) : : "r12", "memory");
    to[0] = a;
    to[1] = b;
    for (uint32_t line = PLACE & ~31u; line < PLACE + 8u; line += 32u)
        __asm__ volatile("mcr p15, 0, %0, c7, c10, 1" : : "r"(line) : "memory");
    __asm__ volatile("mcr p15, 0, %0, c7, c10, 4\n mcr p15, 0, %0, c7, c5, 0\n nop\n nop\n nop" : : "r"(0) : "memory");
    __asm__ volatile("msr cpsr_c, %0" : : "r"(cpsr) : "memory");
}

struct legacy_path { uint16_t volume; char text[258]; };

static void *open_file(const char *name)
{
    struct legacy_path path = {0};
    void *handle = NULL;
    for (uint32_t i = 0; name[i] && i < sizeof path.text - 1u; i++)
        path.text[i] = name[i];
    return File_OpenLegacyPath(&path, FORK_DATA, 1, &handle) == 0 ? handle : NULL;
}

/* The number of the disk, whose lock every jump holds: from any open file. */
static int find_disk(void)
{
    static const char *const names[] = {"/iPod_Control/iTunes/iTunesDB", "/Revision/Extensions/quick-covers.rvx"};
    for (uint32_t k = 0; k < 2u && disk < 0; k++) {
        void *handle = open_file(names[k]);
        for (int i = 0; handle && i < FILES && disk < 0; i++) {
            uint32_t **file = FatFile(i, 0);
            if (file && file[0] && file[0][0])
                disk = *(const uint16_t *)(uintptr_t)(file[0][0] + DISK_NUMBER);
        }
        if (handle)
            File_CloseLegacyHandle(handle);
    }
    return disk >= 0;
}

static void turn(int want)
{
    if (want == on)
        return;
    if (!find_disk()) {
        state = "Not possible: no disk";
        return;
    }
    DiskLock((uint32_t)disk);
    const volatile uint32_t *at = view(PLACE);
    if (!want) {
        write_place(apple[0], apple[1]);
        on = 0;
        state = "Off";
    } else if (at[0] != apple[0] || at[1] != apple[1]) {
        state = "Not possible: other software";
    } else {
        write_place(0xe51ff004u, (uint32_t)(uintptr_t)stub_jump);   /* ldr pc, [pc, #-4] */
        on = 1;
        state = "On";
    }
    DiskUnlock((uint32_t)disk);
}

/* Reading the last cover of Cover Flow's file after its first one, in microseconds: here and Apple's. */
static uint32_t jump_us[2], pieces;

static int read_at(void *handle, uint32_t offset)
{
    uint32_t data[16], got = 0;
    return File_SeekLegacyHandle(handle, offset) == 0 && File_ReadLegacyHandle(handle, data, sizeof data, 0, &got) == 0;
}

static void measure(void)
{
    uint32_t size = 0;
    int was = on;
    pieces = 0;
    void *handle = open_file("/iPod_Control/Artwork/F1055_1.ithmb");
    if (!handle)
        return;
    if (File_GetLegacyHandleSize(handle, &size) == 0 && size > COVER && read_at(handle, size - COVER)) {
        for (int k = 0; k < 2; k++) {
            turn(!k);
            if (on == k || !read_at(handle, 0))
                break;
            passed = 0;
            uint32_t t = Clock_GetMicroseconds();
            read_at(handle, size - COVER);
            jump_us[k] = Clock_GetMicroseconds() - t;
            if (!k)
                pieces = passed;
        }
    }
    File_CloseLegacyHandle(handle);
    turn(was);
}

static char rows[3][32];

static uint32_t page_rows(const struct rv_context *ctx)
{
    (void)ctx;
    return pieces ? 3 : 2;
}

static const char *page_row(const struct rv_context *ctx, uint32_t index, const char **detail)
{
    (void)ctx;
    if (!index) {
        *detail = "Press to switch";
        return state;
    }
    if (!pieces) {
        *detail = "No covers from a sync";
        return "Nothing to measure";
    }
    if (index == 1) {
        *detail = "Cover Flow's file";
        rv_format(rows[0], sizeof rows[0], pieces == 1 ? "In %lu piece" : "In %lu pieces", (unsigned long)pieces);
        return rows[0];
    }
    rv_format(rows[1], sizeof rows[1], "%lu.%02lu ms a jump", (unsigned long)(jump_us[0] / 1000u),
              (unsigned long)(jump_us[0] / 10u % 100u));
    rv_format(rows[2], sizeof rows[2], "Apple's way: %lu.%02lu ms", (unsigned long)(jump_us[1] / 1000u),
              (unsigned long)(jump_us[1] / 10u % 100u));
    *detail = rows[2];
    return rows[1];
}

static int page_select(const struct rv_context *ctx, uint32_t index)
{
    (void)ctx;
    if (!index)
        turn(!on);
    return 0;
}

static const struct rv_screen screens[] = {
    RV_SCREEN_DYNAMIC_LIST("quick", "Quick Covers", page_rows, page_row, page_select, .dynamic.detail = RV_DETAIL_BELOW),
};

static void open_page(const struct rv_context *ctx)
{
    (void)ctx;
    measure();
    api->ui_push(self, "quick", NULL);
}

static const struct rv_menu_entry entries[] = {
    RV_MENU_ENTRY(RV_MENU_SETTINGS, RV_SETTINGS_ABOUT, RV_ROW_ACTION("Quick Covers", open_page),
                  .caption = "Covers sooner in Cover Flow"),
};

static void unload(void)
{
    turn(0);
}

static const struct rv_descriptor extension = {
    .size = sizeof extension,
    RV_SCREENS(screens),
    RV_ENTRIES(entries),
    .unload = unload,
};

const struct rv_descriptor *rv_module_entry(const struct rv_api *core, rv_extension_handle handle)
{
    api = core;
    self = handle;
    turn(1);
    return &extension;
}
