/* SPDX-License-Identifier: GPL-3.0-only */
/* Quick Memory: Apple's memory manager keeps its free pieces in one list sorted by size and searches it from the
 * start for every request (0x08192814) and every return (0x08192d00). This adds an index (index.h) at the five places
 * that search or change the list. All five run under the heap's own lock, and so do switching this on and off.
 * The list, the pieces handed out and everything else stay exactly Apple's. */
#include "osos-2.0.5.h"
#include "rv_api.h"
#include "rv_libc.h"
#include "rv_menus.h"
#include "rv_ui.h"

#define W(a) (*(uint32_t *)(uintptr_t)(a))
#define HEAD(p) W(p)
#define NEXT(p) W((p) + 4u)
#define PREV(p) W((p) + 8u)
#include "index.h"

#define ARM_CODE __attribute__((noinline, used, target("arm"), optimize("O2")))
#define LIST_START 0xd0u                            /* in the heap object */
#define HeapLock ((void (*)(uint32_t))0x081930b8u)
#define HeapUnlock ((void (*)(uint32_t))0x081927d0u)

static const struct rv_api *api;
static rv_extension_handle self;
static struct index ix;
static uint32_t before_us[2], now_us[2];
static const char *state = "Off";

#ifdef CHECK                                        /* test build: compare every answer with Apple's search */
static struct { uint32_t magic[2], finds, wrong, others, drops, notes; } check = {{0x4b434d51u, 0x51434d4bu}, 0, 0, 0, 0, 0};
#define COUNT(what) (check.what++)
#else
#define COUNT(what) ((void)0)
#endif

static inline uint32_t find(uint32_t heap, uint32_t size)
{
    if (heap != ix.heap) {
        COUNT(others);
        return plain_find(heap + LIST_START, size);
    }
    uint32_t piece = index_find(&ix, size);
#ifdef CHECK
    COUNT(finds);
    if (piece != plain_find(heap + LIST_START, size))
        COUNT(wrong);
#endif
    return piece;
}

/* A request: the piece to use, or 0. Apple's code unlinks it right after. */
ARM_CODE static uint32_t quick_take(uint32_t heap, uint32_t size)
{
    uint32_t piece = find(heap, size);
    if (piece && heap == ix.heap)
        index_drop(&ix, piece, size_of(piece));
    return piece;
}

/* A neighbour that is being joined leaves the list. */
ARM_CODE static void quick_unlink(uint32_t heap, uint32_t piece, uint32_t size)
{
    uint32_t next = NEXT(piece), prev = PREV(piece);
    if (heap == ix.heap) {
        COUNT(drops);
        index_drop(&ix, piece, size);
    }
    if (prev)
        NEXT(prev) = next;
    if (next)
        PREV(next) = prev;
}

/* A returned piece goes before the first one that is at least as big. */
ARM_CODE static void quick_put(uint32_t heap, uint32_t piece)
{
    uint32_t next = find(heap, size_of(piece)), prev;
    if (next) {
        prev = PREV(next);
        PREV(next) = piece;
    } else if (heap == ix.heap) {
        prev = ix.last;
    } else {
        for (prev = heap + LIST_START; NEXT(prev);)
            prev = NEXT(prev);
    }
    NEXT(piece) = next;
    PREV(piece) = prev;
    NEXT(prev) = piece;
    if (heap == ix.heap) {
        COUNT(notes);
        index_note(&ix, piece, next);
    }
}

/* From Apple's code to the functions above and back, with the registers Apple's code goes on to use kept. */
extern const uint32_t stub_take[], stub_next[], stub_prev[], stub_put[], stub_grow[];
__asm__(
    ".section .text.stubs,\"ax\",%progbits\n .arm\n .balign 4\n"
    "stub_take:\n"                                  /* r5 heap, r1 size; gives r2, r0 = 0 */
    " push {r1, r3}\n mov r0, r5\n bl quick_take\n mov r2, r0\n mov r0, #0\n pop {r1, r3}\n ldr pc, =0x08192858\n"
    "stub_next:\n"                                  /* r0 heap, r1 the returned piece, r2 the free one after it */
    " push {r0, r1}\n mov r1, r2\n ldr r2, [r1]\n bic r2, r2, #0xc0000003\n bl quick_unlink\n pop {r0, r1}\n"
    " ldr pc, =0x08192d70\n"
    "stub_prev:\n"                                  /* r0 heap, r2 the free one before it, ip its old size */
    " push {r0, r2}\n mov r1, r2\n mov r2, ip\n bl quick_unlink\n pop {r0, r2}\n ldr pc, =0x08192dec\n"
    "stub_put:\n"                                   /* r0 heap, r1 the piece */
    " push {r0, r1}\n bl quick_put\n pop {r0, r1}\n ldr pc, =0x08192eac\n"
    "stub_grow:\n"                                  /* r6 heap, r0 the free piece after a growing one */
    " mov r1, r0\n ldr r2, [r0]\n bic r2, r2, #0xc0000003\n mov r0, r6\n bl quick_unlink\n ldr pc, =0x08192b6c\n"
    " .ltorg\n .previous\n");

struct place { uint32_t at, was[2]; const uint32_t *stub; };
static const struct place places[] = {
    {0x08192830u, {0xe28520d0u, 0xea000004u}, stub_take},
    {0x08192d50u, {0xe5923004u, 0xe3530000u}, stub_next},
    {0x08192dccu, {0xe5921004u, 0xe3510000u}, stub_prev},
    {0x08192e1cu, {0xe29020d0u, 0x0a00000eu}, stub_put},
    {0x08192b4cu, {0xe5901008u, 0xe3510000u}, stub_grow},
};
#define PLACES (sizeof places / sizeof places[0])

/* The two words of a place, through the uncached view if the normal one is read-only (as RevisionOS does it). */
ARM_CODE static volatile uint32_t *view(uint32_t at)
{
    uint32_t table;
    __asm__ volatile("mrc p15, 0, %0, c2, c0, 0" : "=r"(table));
    uint32_t rights = ((volatile uint32_t *)(uintptr_t)(table & ~0x3fffu))[0x08000000u >> 20] & 0xc00u;
    return (volatile uint32_t *)(uintptr_t)(rights ? at : at | DRAM_UNCACHED_ALIAS);
}

ARM_CODE static void write_places(int on)
{
    uint32_t cpsr;
    __asm__ volatile("mrs %0, cpsr\n orr r12, %0, #0xc0\n msr cpsr_c, r12" : "=r"(cpsr) : : "r12", "memory");
    for (uint32_t i = 0; i < PLACES; i++) {
        volatile uint32_t *to = view(places[i].at);
        to[0] = on ? 0xe51ff004u : places[i].was[0];            /* ldr pc, [pc, #-4] */
        to[1] = on ? (uint32_t)(uintptr_t)places[i].stub : places[i].was[1];
        for (uint32_t a = places[i].at & ~31u; a < places[i].at + 8u; a += 32u)
            __asm__ volatile("mcr p15, 0, %0, c7, c10, 1" : : "r"(a) : "memory");
    }
    __asm__ volatile("mcr p15, 0, %0, c7, c10, 4\n mcr p15, 0, %0, c7, c5, 0\n nop\n nop\n nop" : : "r"(0) : "memory");
    __asm__ volatile("msr cpsr_c, %0" : : "r"(cpsr) : "memory");
}

/* On or off, under the heap's lock, so no thread is inside the changed code meanwhile. */
static void turn(int on)
{
    uint32_t heap = (uint32_t)(uintptr_t)MainHeap;
    if (!heap || (on != 0) == (ix.heap != 0))
        return;
    HeapLock(heap);
    if (on) {
        int fits = 1;
        for (uint32_t i = 0; i < PLACES; i++) {
            const volatile uint32_t *at = view(places[i].at);
            if (at[0] != places[i].was[0] || at[1] != places[i].was[1])
                fits = 0;
        }
        if (!fits) {
            state = "Not possible: other software";
        } else if (!index_build(&ix, heap + LIST_START)) {
            state = "Not possible: list not in order";
        } else {
            ix.heap = heap;
            write_places(1);
            state = "On";
        }
    } else {
        write_places(0);
        ix.heap = 0;
        state = "Off";
    }
    HeapUnlock(heap);
}

/* Best of three, in microseconds: 100 small and 100 big pieces, taken and returned. */
static void measure(uint32_t *to)
{
    for (uint32_t k = 0; k < 2; k++) {
        to[k] = ~0u;
        for (uint32_t i = 0; i < 3; i++) {
            uint32_t t = Clock_GetMicroseconds();
            for (uint32_t j = 0; j < 100; j++)
                Heap_Free(Heap_AllocateZeroed(k ? 3000 : 40));
            t = Clock_GetMicroseconds() - t;
            if (t < to[k])
                to[k] = t;
        }
    }
}

static char rows[4][48];

static uint32_t page_rows(const struct rv_context *ctx)
{
    (void)ctx;
    return 3;
}

static const char *page_row(const struct rv_context *ctx, uint32_t index, const char **detail)
{
    (void)ctx;
    if (!index) {
        *detail = "Press to switch";
        return state;
    }
    uint32_t k = index - 1u;
    rv_format(rows[k], sizeof rows[k], k ? "100 big pieces" : "100 small pieces");
    rv_format(rows[k + 2u], sizeof rows[0], "%lu.%02lu ms, Apple %lu.%02lu ms", (unsigned long)(now_us[k] / 1000u),
              (unsigned long)(now_us[k] / 10u % 100u), (unsigned long)(before_us[k] / 1000u),
              (unsigned long)(before_us[k] / 10u % 100u));
    *detail = rows[k + 2u];
    return rows[k];
}

static int page_select(const struct rv_context *ctx, uint32_t index)
{
    (void)ctx;
    if (!index)
        turn(!ix.heap);
    return 0;
}

static const struct rv_screen screens[] = {
    RV_SCREEN_DYNAMIC_LIST("quick", "Quick Memory", page_rows, page_row, page_select, .dynamic.detail = RV_DETAIL_BELOW),
};

static void open_page(const struct rv_context *ctx)
{
    (void)ctx;
    int was = ix.heap != 0;
    turn(0);
    measure(before_us);
    turn(1);
    measure(now_us);
    if (!was)
        turn(0);
    api->ui_push(self, "quick", NULL);
}

static const struct rv_menu_entry entries[] = {
    RV_MENU_ENTRY(RV_MENU_SETTINGS, RV_SETTINGS_ABOUT, RV_ROW_ACTION("Quick Memory", open_page),
                  .caption = "Finds free memory faster"),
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
