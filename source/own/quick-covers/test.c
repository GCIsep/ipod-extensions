/* On the PC: walk() against Apple's loop, written out from the firmware, on random files.  gcc -O2 test.c && a.out */
#include "walk.h"
#include <stdio.h>
#include <stdlib.h>
static uint32_t apple_step(const struct piece *t, uint32_t c, uint32_t *next, uint32_t want)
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
int main(void)
{
    static struct piece t[600];
    unsigned long tests = 0, ends = 0, missing = 0;
    for (int round = 0; round < 60000; round++) {
        int n = 1 + rand() % (round % 50 ? 12 : 500);
        uint32_t total = 0, slot[600];
        for (int i = 0; i < n; i++) slot[i] = (uint32_t)i;
        for (int i = n - 1; i > 0; i--) { int j = rand() % (i + 1); uint32_t s = slot[i]; slot[i] = slot[j]; slot[j] = s; }
        for (int i = 0; i < n; i++) { t[i].start = 2 + slot[i] * 9; t[i].count = 1 + rand() % 9; total += t[i].count; }
        t[n].start = t[n].count = 0;
        for (int k = 0; k < 20; k++) {
            int i = rand() % n;
            uint32_t c = t[i].start + rand() % t[i].count, left = 1 + rand() % (total + 3), a = c, b = c, l = left, passed;
            if (k == 0) { a = b = c = 9 * (uint32_t)n + 50; }
            uint32_t failed = 0;
            while (l) { uint32_t r = apple_step(t, a, &a, l); if (!r) { failed = 1; break; } l -= r; }
            uint32_t r = walk(t, &b, left, &passed);
            tests++; missing += failed; ends += !failed && a == t[n - 1].start + t[n - 1].count - 1u;
            if (failed ? r != left || b != c : r || a != b) { printf("DIFFERENT round %d: %u %u, left %u/%u\n", round, a, b, l, r); return 1; }
        }
    }
    printf("%lu jumps the same (%lu to the end of the file, %lu refused)\n", tests, ends, missing);
    return 0;
}
