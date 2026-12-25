/* PC test: the same random requests on two copies of a heap that works like Apple's, one with the plain search and
 * one with the index. After every step the two memories must be the same byte for byte. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MEM (12u << 20)
static uint8_t *M;
#define W(a) (*(uint32_t *)(M + (a)))
#define HEAD(p) W(p)
#define NEXT(p) W((p) + 4u)
#define PREV(p) W((p) + 8u)
#include "index.h"
#define START 16u
#define S(a) (W(a) & SIZE_MASK)
static struct index ix; static int fast; static uint64_t steps;
static uint32_t find(uint32_t s) { if (fast) { uint32_t f = index_find(&ix, s); if (steps % 64 == 0 && f != plain_find(START, s)) { printf("FOUND ANOTHER PIECE\n"); exit(1); } return f; } uint32_t p = NEXT(START); while (p && size_of(p) < s) { p = NEXT(p); steps++; } return p; }
static void unlink_piece(uint32_t p, uint32_t size) { if (fast) index_drop(&ix, p, size); if (PREV(p)) NEXT(PREV(p)) = NEXT(p); if (NEXT(p)) PREV(NEXT(p)) = PREV(p); }
static void put(uint32_t p)                      /* 0x08192d00 */
{
    uint32_t q = p + S(p);
    if (HEAD(q) & 1u) { uint32_t s = S(q); HEAD(p) += s; unlink_piece(q, s); }
    if (HEAD(p) & 2u) { uint32_t s = W(p - 4u); q = p - s; if (S(q) != s || !(HEAD(q) & 1u)) abort(); HEAD(q) += S(p); unlink_piece(q, s); p = q; }
    HEAD(p) |= 1u; q = p + S(p); HEAD(q) |= 2u; W(q - 4u) = S(p);
    uint32_t n = find(S(p)), b;
    if (fast) b = n ? PREV(n) : ix.last; else if (n) b = PREV(n); else for (b = START; NEXT(b); ) b = NEXT(b);
    NEXT(p) = n; PREV(p) = b; NEXT(b) = p; if (n) PREV(n) = p;
    if (fast) index_note(&ix, p, n);
}
static uint32_t get(uint32_t s)                  /* 0x08192814 */
{
    uint32_t p = find(s), r;
    if (!p) return 0;
    HEAD(p + S(p)) &= ~2u; unlink_piece(p, S(p)); HEAD(p) &= ~1u;
    if (S(p) <= ((s + 19u) & SIZE_MASK)) return p;
    HEAD(p) -= s; r = p + S(p); HEAD(r) = s; put(p); return r;
}
static int grow(uint32_t p, uint32_t s)          /* the in-place part of 0x08192a34 */
{
    uint32_t have = S(p), q = p + have;
    if (have < s) { if (!(HEAD(q) & 1u) || have + S(q) < s) return 0; HEAD(p) += S(q); unlink_piece(q, S(q)); HEAD(p + S(p)) &= ~2u; }
    if (S(p) > ((s + 19u) & SIZE_MASK)) { uint32_t rest = S(p) - s, r = p + s; HEAD(p) = s | (HEAD(p) & ~SIZE_MASK); HEAD(r) = rest; put(r); }
    return 1;
}
static uint8_t *A[2];
static void both(int which) { M = A[which]; fast = which; }
int main(int c, char **v)
{
    uint32_t seed = c > 1 ? atoi(v[1]) : 1, ops = c > 2 ? atoi(v[2]) : 1000000; srand(seed);
    static uint32_t live[60000]; uint32_t n = 0, most = 0, fails = 0;
    for (int i = 0; i < 2; i++) { A[i] = calloc(1, MEM); both(i); HEAD(START) = 0; uint32_t p = 40u; HEAD(p) = MEM - 64u; HEAD(p + S(p)) = 0; if (i) { if (!index_build(&ix, START)) abort(); } put(p); }
    uint32_t want = 2000 + rand() % 20000;
    for (uint32_t i = 0; i < ops; i++) {
        uint32_t r = rand(), out[2]; if (i % 50000 == 0) want = 500 + rand() % 22000;
        uint32_t k = r % 100, z = k < 70 ? rand() % 120 : k < 92 ? rand() % 2000 : k < 99 ? rand() % 40000 : rand() % 900000; z = (z + 3u) & ~3u; z += 8u; if (z < 16u) z = 16u; z = (z + 7u) & ~7u;
        int op = (n < want) ? (rand() % 10 < 6 ? 0 : rand() % 5 ? 1 : 2) : (rand() % 10 < 4 ? 0 : 1);
        if (op && !n) op = 0;
        uint32_t at = n ? (((uint32_t)rand() << 15) ^ rand()) % n : 0;
        for (int w = 0; w < 2; w++) { both(w);
            if (op == 0) out[w] = get(z); else if (op == 1) { put(live[at]); out[w] = 0; } else out[w] = grow(live[at], z); }
        if (out[0] != out[1]) { printf("DIFFERENT at %u op %d: %x %x\n", i, op, out[0], out[1]); return 1; }
        if (op == 0) { if (out[0] && n < 60000) { live[n++] = out[0]; int b = rand(); for (int w = 0; w < 2; w++) memset(A[w] + out[0] + 8, b, 8); } else if (!out[0]) fails++; else { n = n; for (int w = 0; w < 2; w++) { both(w); put(out[0]); } } }
        if (op == 1) live[at] = live[--n];
        if (i % 4096 == 0 || i + 1 == ops) {
            if (memcmp(A[0], A[1], MEM)) { printf("MEMORY DIFFERS at %u\n", i); return 1; }
            static struct index y; both(1); if (!index_build(&y, START) || memcmp(y.first, ix.first, sizeof y.first) || memcmp(y.used, ix.used, sizeof y.used) || y.last != ix.last || y.summary != ix.summary) { printf("INDEX WRONG at %u\n", i); return 1; }
            uint32_t f = 0; for (uint32_t p = NEXT(START); p; p = NEXT(p)) f++; if (f > most) most = f; }
    }
    printf("seed %u: %u steps the same, most free pieces %u, refused requests %u, plain search looked at %.0f pieces a step\n", seed, ops, most, fails, (double)steps / ops); return 0;
}
