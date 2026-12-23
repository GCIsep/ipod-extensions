# Folder Sync+

RevisionOS's **Folder Sync 0.1.2** by 0xAu, with a safer cover list. Folder Sync is the extension that lets you copy
music to the iPod like a USB stick: it reads `/Music` and `/Playlists` at every start and after every USB connection,
and puts the songs, playlists and covers in the iPod's own library. All of that is 0xAu's work and works the same here.

## What was wrong
Folder Sync keeps the covers it made in `Revision/Data/Extensions/foldersync/covers.db`. When reading `/Music` stopped
halfway (a folder it couldn't read, too little memory, folders nested more than 32 deep), it still rewrote that file,
with only the folders it had seen so far. Every other cover was thrown away and had to be made again at the next start.
On our iPod (1,514 album folders) the list was once cut off at the letter L, and remaking 796 covers looked like an
iPod that wouldn't start.

## What changed
1. **The cover list survives a failed scan** (`libsync.c`, `sync_bridge.c`). `ls_result.scanned` says whether all of
   `/Music` was read. If not, `sync_library()` drops the partial folder list, so `fs_artdb_update()` keeps `covers.db`
   as it is. The song library was already safe: Folder Sync doesn't write it after a failed scan.
2. **Songs can be marked as having artwork** (`libsync.c`, `set_art()`), only on iPods where our own PC sync has put
   pictures in `iPod_Control/Artwork` (it looks for `/iPodSync/artwork.json`). Everywhere else this does nothing. The
   PC sync isn't published. Without the pictures the mark would only slow the menus down, which is why it's guarded.

Every changed place in the C files has a `[mod]` comment. Changed on 2026-12-23 by Gameclash.

## Tests
- Folder Sync's own host tests, plus `test_scan_stops_halfway` and `test_art_flags` for the two changes.
- In an emulated iPod with 26 albums and one unreadable folder in the middle: Folder Sync 0.1.2 kept 12 covers of 26,
  this version 26 of 26.
- Version 0.1.3 hasn't run on a real iPod yet.

## Building
```sh
python build.py <sdk-dir> <out-dir> <toolchain>/bin/arm-none-eabi-
# host tests (gcc; SDK = the staged RevisionOS SDK)
cc -std=c11 -O1 -g -Wall -Wextra -fsanitize=address,undefined -DFOLDERSYNC_HOST_TEST -I. -I$SDK \
  tests/test_foldersync.c libsync.c rbjpeg.c tjpgd.c cover.c dither565.c -lm -o test && ASAN_OPTIONS=detect_leaks=0 ./test
```

## Credits and licence
GPL-3.0-only. Folder Sync by 0xAu, from [RevisionOS](https://github.com/aurelian-th/ipod-things), adapted there from
IpodOS-Research. JPEG code from Rockbox (`rbjpeg.c`) and ChaN's TJpgDec (`tjpgd.c`), under the terms in those files.
