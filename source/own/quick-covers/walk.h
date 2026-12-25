/* SPDX-License-Identifier: GPL-3.0-only */
/* Where a jump inside a file ends. A file is a list of pieces {first cluster, clusters}, in file order, ended by a
 * piece of 0 clusters. Apple's step (0x082d8904) goes to the end of ONE piece and looks for the next one from the start
 * of the list, so a jump over n pieces costs about n * n / 2 looks. This walks the list once and ends where Apple does. */
#ifndef WALK_H
#define WALK_H
#include <stdint.h>

struct piece { uint32_t start, count; };

/* Moves *cluster on by `left` clusters; returns how many are still to go: 0, or `left` when the cluster is in no piece. */
static inline __attribute__((always_inline)) uint32_t walk(const struct piece *p, uint32_t *cluster, uint32_t left,
                                                           uint32_t *passed)
{
    uint32_t at = *cluster, n = 0;
    while (p->count && at - p->start >= p->count)
        p++;
    if (!p->count)
        return left;
    for (;;) {
        uint32_t here = p->start + p->count - at;
        n++;
        if (left < here) {
            at += left;
            break;
        }
        left -= here;
        if (!p[1].count) {                          /* the end of the file: Apple stays on its last cluster */
            at = p->start + p->count - 1u;
            break;
        }
        at = (++p)->start;
        if (!left)
            break;
    }
    *cluster = at;
    *passed = n;
    return 0;
}
#endif
