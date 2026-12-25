/* SPDX-License-Identifier: GPL-3.0-only */
/* An index over Apple's sorted list of free memory pieces. The list itself stays exactly as Apple keeps it (sorted
 * by size, a returned piece goes before the others of its size); the index only says where each size starts, so the
 * search begins next to the answer. Pieces are 32-bit references; HEAD/NEXT/PREV reach their three words. */
#define SIZE_MASK 0x3ffffffcu
#define FINE 128u                                   /* below 1 KB: one class per 8 bytes */
#define CLASSES (FINE + 16u * 16u)                  /* above: 16 per doubling, up to 64 MB */

struct index {
    uint32_t heap;                                  /* 0 while off */
    uint32_t start;                                 /* the list's head piece, size 0 */
    uint32_t last;                                  /* its last piece, or start */
    uint32_t summary;                               /* which words of used[] aren't 0 */
    uint32_t used[CLASSES / 32u];
    uint32_t first[CLASSES];                        /* the first piece of each class, or 0 */
};

static inline uint32_t size_of(uint32_t piece) { return HEAD(piece) & SIZE_MASK; }

static inline uint32_t class_of(uint32_t size)
{
    if (size < 1024u)
        return size >> 3;
    uint32_t top = 31u - (uint32_t)__builtin_clz(size);
    uint32_t c = FINE + ((top - 10u) << 4) + ((size >> (top - 4u)) & 15u);
    return c < CLASSES ? c : CLASSES - 1u;
}

/* The first piece of at least `size`, or 0. */
static inline uint32_t index_find(const struct index *x, uint32_t size)
{
    uint32_t c = class_of(size), piece = x->first[c];
    if (!piece) {
        uint32_t word = c >> 5, bits = x->used[word] & ~((2u << (c & 31u)) - 1u);
        if (!bits) {
            uint32_t words = x->summary & ~((2u << word) - 1u);
            if (!words)
                return 0;
            word = (uint32_t)__builtin_ctz(words);
            bits = x->used[word];
        }
        return x->first[(word << 5) + (uint32_t)__builtin_ctz(bits)];
    }
    while (piece && size_of(piece) < size)
        piece = NEXT(piece);
    return piece;
}

/* `piece` is about to leave the list; `size` is what it had when it was listed. */
static inline void index_drop(struct index *x, uint32_t piece, uint32_t size)
{
    uint32_t c = class_of(size);
    if (x->last == piece)
        x->last = PREV(piece);
    if (x->first[c] != piece)
        return;
    uint32_t next = NEXT(piece);
    if (next && class_of(size_of(next)) == c) {
        x->first[c] = next;
        return;
    }
    x->first[c] = 0;
    if (!(x->used[c >> 5] &= ~(1u << (c & 31u))))
        x->summary &= ~(1u << (c >> 5));
}

/* `piece` was put before `next` (0: at the end). */
static inline void index_note(struct index *x, uint32_t piece, uint32_t next)
{
    uint32_t c = class_of(size_of(piece));
    if (!next)
        x->last = piece;
    if (x->first[c] && x->first[c] != next)
        return;
    x->first[c] = piece;
    x->used[c >> 5] |= 1u << (c & 31u);
    x->summary |= 1u << (c >> 5);
}

/* Takes stock of the list. 0 if it isn't in the order Apple keeps, and then nothing may use the index. */
static int index_build(struct index *x, uint32_t start)
{
    uint32_t before = start, size = 0, n = 0;
    x->summary = 0;
    for (uint32_t i = 0; i < CLASSES / 32u; i++)
        x->used[i] = 0;
    for (uint32_t i = 0; i < CLASSES; i++)
        x->first[i] = 0;
    for (uint32_t piece = NEXT(start); piece; piece = NEXT(piece)) {
        uint32_t s = size_of(piece), c = class_of(s);
        if (PREV(piece) != before || s < size || s < 16u || !(HEAD(piece) & 1u) || ++n > 1000000u)
            return 0;
        if (!x->first[c]) {
            x->first[c] = piece;
            x->used[c >> 5] |= 1u << (c & 31u);
            x->summary |= 1u << (c >> 5);
        }
        before = piece;
        size = s;
    }
    x->start = start;
    x->last = before;
    return 1;
}

/* Apple's own search: from the start, one by one. */
static uint32_t plain_find(uint32_t start, uint32_t size)
{
    uint32_t piece = NEXT(start);
    while (piece && size_of(piece) < size)
        piece = NEXT(piece);
    return piece;
}
