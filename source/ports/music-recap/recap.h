/* SPDX-License-Identifier: GPL-3.0-only */
#ifndef RECAP_H
#define RECAP_H
#include "rv_libc.h"

enum { MAX_PAGES = 11, NAME_BYTES = 160 };

struct story {
    const char *heading;
    char headline[NAME_BYTES], line1[NAME_BYTES], line2[64];
    unsigned size, theme, stars, song_title;
    uint64_t dbid;
};

struct recap {
    int count;
    struct story pages[MAX_PAGES];
    char names[5][NAME_BYTES], counts[5][24];
};

enum { DETAIL_BYTES = 56 };

enum scan_result { SCAN_FAILED = -1, SCAN_MORE, SCAN_READY, SCAN_RETRY };

struct recap_date {
    unsigned year, month, day;
};

struct library {
    struct scan *scan;
    int buffered;
    const char *error;
    char detail[DETAIL_BYTES];
};

void *scan_alloc(unsigned bytes);
void scan_free(void *ptr);
enum scan_result scan_step(struct library *db, struct recap *out,
                           struct recap_date today);
void scan_close(struct library *db);
/* (RevisionOS port) "sleep artists", one per line (case ignored): their plays are kept out of the recap and
 * get a page of their own. From /Revision/Data/Extensions/music-recap/sleep.txt, which the PC sync writes. */
void scan_set_sleep_artists(const char *text, unsigned bytes);
#endif
