# Gameclash iPod extensions for RevisionOS

Extensions for the **iPod classic running [RevisionOS](https://github.com/aurelian-th/ipod-things) 1.80**:
four [RepriseOS](https://github.com/RepriseOS/extensions) extensions ported to RevisionOS, plus a few of our own.

> **Tested on one iPod classic 6.5G.** Everything here is built for RevisionOS 1.80 (extension API 1.80) and may
> stop loading after a RevisionOS update until it's rebuilt. Use at your own risk, and read
> [If something goes wrong](#if-something-goes-wrong) before you start.

## The extensions

| Extension | What it does | Status |
|---|---|---|
| [Surround](#surround) | A wider stage on headphones | Tested on hardware |
| [Bass Enhancement](#bass-enhancement) | Fuller bass, clearer mids, five strengths | Tested on hardware |
| [Sleep Timer](#sleep-timer) | Apple's sleep timer from Now Playing's menu | Tested on hardware |
| [No Standby Clock](#no-standby-clock) | Keeps Now Playing instead of the big standby clock | Tested on hardware |
| [Software Hold](#software-hold) | Hold Play/Pause to lock the click wheel, for a broken Hold switch, with a padlock in the status bar | Tested on hardware |
| [Video Resume](#video-resume) | Movies and TV episodes continue where you stopped, a Continue Watching list, Next Episode, and the screen stays lit during video | Tested on hardware |
| [Lyrics+](#lyrics) | RevisionOS Lyrics with a timing nudge per song | Tested on hardware |
| [Song Stats](#song-stats) | Plays, last played, date added and skips, right in Now Playing | Tested on hardware |
| [Random Album](#random-album) | One button that plays a random album start to finish | Tested on hardware |
| [Long Track Resume](#long-track-resume) | Mixes and live sets of 20 minutes or more continue where you stopped | Tested on hardware |
| [Battery Stats](#battery-stats) | Charge, time left, drain and last full charge in Settings | Tested on hardware |
| [Search Covers](#search-covers) | Album covers in Music > Search instead of Apple's icons | Tested on hardware |
| [Now Playing Cover](#now-playing-cover) | The playing song's cover beside Now Playing on the main menu | Tested on hardware |
| [Subtitle Language](#subtitle-language) | Choose which subtitles a video with several languages shows | Tested on hardware |
| [Quick Memory](#quick-memory) | Menus react sooner: free memory is found at once instead of by searching a long list | Tested on hardware |
| [Quick Covers](#quick-covers) | For a slow Cover Flow: covers come sooner when the cover files lie in many pieces on the disk | Tested on hardware |
| [Folder Sync+](#folder-sync) | RevisionOS's Folder Sync, without losing your covers when a sync goes wrong | **New version, tested in an emulator, not yet on hardware** |
| [Music Recap](#music-recap) | Your listening stats every December | **Port, latest changes not yet tested on hardware** |

## Installing

### With Revision Manager (easiest)
1. In Revision Manager, open the **Store**, go to its **repositories** (sources) and add:
   ```
   https://gcisep.github.io/ipod-extensions/catalog.json
   ```
2. Install the extensions you want. Updates show up in the Store too.
3. On the iPod, go to **Settings > Extensions** and turn each new one **on** (they start off).

### By hand (if the Store doesn't work for you)
Some people get errors from Revision Manager, for example on iPods with a big (over 128 GB) storage mod. The
extensions are single files, so you can copy them yourself:
1. Download the `.rvx` files you want from the [`Extensions`](Extensions) folder.
2. Put the iPod in disk mode (plug it in; it shows up as a drive on your computer).
3. Copy the `.rvx` files into the `Revision/Extensions/` folder on the iPod.
4. Eject the iPod, then turn the extensions on in **Settings > Extensions**.

To update, copy the new `.rvx` over the old one. To remove one, turn it off and delete its `.rvx`.

## If something goes wrong
- **Hold Previous while the iPod starts** to boot with all extensions off. Then turn off the one that misbehaves in
  Settings > Extensions.
- If an extension crashes, RevisionOS shows a crash screen and saves a report in `Revision/Crashes/` at the next
  start. Please [open an issue](https://github.com/GCIsep/ipod-extensions/issues) and attach it. Don't report problems
  with these extensions to the RevisionOS or RepriseOS authors: they didn't make these versions.

## How to use each one

### Surround
Settings, after Sound Check. Delays the right channel by a few milliseconds outside a band you keep in place, for a
wider sound on headphones. *(RepriseOS port.)*

### Bass Enhancement
Settings, after Sound Check. Five fixed filters scaled by a strength from 25 to 100 %, with the level kept under full
scale so it doesn't clip. Press Menu to leave its screen. *(RepriseOS port.)*

### Sleep Timer
In Now Playing, open the context menu (hold Select) and pick a sleep timer. The minutes left show on the Off row.
*(RepriseOS port; RevisionOS 1.80 has no status-bar icons, so there's no indicator in the title bar.)*

### No Standby Clock
While music plays, the iPod keeps Now Playing on screen (backlight off) instead of switching to Apple's big standby
clock. Nothing to set.

### Software Hold
For iPods whose Hold switch is broken.
- **Hold Play/Pause** (about a second) to lock: "Locked" shows briefly and the click wheel and buttons are ignored.
- **Hold Play/Pause again** to unlock.
- While it's locked, Apple's padlock shows in the status bar.
- While it's on, holding Play/Pause **no longer turns the iPod off**. The iPod still goes to sleep by itself when
  it's paused or idle.

### Video Resume
Movies and TV episodes continue where you stopped them, 5 seconds back. If you watched to the last minute, the next
play starts from the beginning. It saves positions every 30 seconds, on pause and when you change video, in
`Revision/Data/Extensions/video-resume/positions.txt`. Only movies, TV shows and rentals of 3 minutes or more;
music videos and podcasts are left alone.

**Continue Watching** (Videos menu): the videos you stopped halfway, most recently watched first, with the
show and the time left. Select one and it plays from where you stopped.

**Next Episode**: in the last 3 minutes of a TV episode that's the last thing playing, the show's next episode is
added after it, so it plays on (and resumes, if you'd started it). "Next" goes by the episode files' paths in natural
order, so `Season 2` comes before `Season 10` and `S01E09` before `S01E10`. Not in a shuffled list.

**Screen stays lit**: while a video plays (not paused), the iPod is told a button was pressed every 2 seconds, so the
backlight doesn't go off mid-movie. Paused, it turns off at your Backlight setting as usual.

### Lyrics+
RevisionOS's Lyrics extension (0.3.1) plus a way to fix lyrics that are early or late. **Turn the stock Lyrics
extension off** while you use this one.
1. On the lyrics screen of a song with synced lyrics, **hold Select** until the timing bar shows.
2. **Turn the wheel** to move the lyrics earlier or later, in 0.1 s steps.
3. **Press Select** to save. It's remembered for that song (in
   `Revision/Data/Extensions/lyrics-plus/offsets.txt`).

### Song Stats
In Now Playing, keep pressing **Select** through the pages (scrubber, rating, shuffle). One more press after the
**Shuffle** page and the title, artist and album lines show the song's stats instead:

```
12 plays · 1 h 12 min
Played yesterday
Added 4 Mar 25 · 3 skips
```

Press Select again (or Menu, or change song) to get the song's lines back; they also come back by themselves after
15 seconds. Music only. It learns which line is which from a song whose title, artist and album all differ, so on the
very first song after a restart it may need one more song before it works.

### Random Album
A **Random Album** row in the main menu (near Playlists): it picks an album at random and plays it from its first
track to its last (disc, then track number), then opens Now Playing. Albums of fewer than 4 songs (singles) are passed
over while there are others, and the same album doesn't come up twice in a row. It starts from a random song, so longer
albums come up a little more often.

### Long Track Resume
Music tracks of 20 minutes or more (mixes, live sets, long pieces) continue where you stopped them, 5 seconds back.
Played to the last minute, the next play starts from the beginning. Nothing to set. Audiobooks and podcasts are left to
Apple's own resume. Positions are kept in `Revision/Data/Extensions/long-resume/positions.txt`.

### Battery Stats
**Settings > Battery** (after About):

```
73%                        On battery
About 9 h left             at 3.1% per hour of use
Unplugged 5 h 20 min ago   used 18%, awake 2 h 10 min
Last full charge           21 Dec, 14:05
```

The charge is read once a minute the way RevisionOS's Battery Percentage reads it. The drain counts only the minutes
the iPod is awake on battery (asleep it uses almost nothing), so "time left" means time of use. The estimate appears
after about 15 minutes of use since unplugging. Kept in `Revision/Data/Extensions/battery-stats/state.bin`, so a
restart doesn't lose it.

### Search Covers
Songs and albums in **Music > Search** show their cover. Apple's search only draws an icon for each kind of result.
Artists, and songs without a cover, keep the icon. Nothing to set.

### Now Playing Cover
With the highlight on **Now Playing** in the main menu, the picture on the right is the playing song's cover instead of
Apple's music note. A song without a cover keeps the note. Nothing to set.

### Subtitle Language
For videos with subtitles in more than one language: **Videos > Subtitles**, pick a language. It counts from the next
video you open. Apple's own Subtitles setting (Videos > Settings) must be on.
- A video without that language shows the subtitles it would show anyway.
- **Automatic** is Apple's choice: usually the last subtitle track in the file.
- It works with subtitle tracks inside MP4/M4V files that are marked with their language, not with subtitles that are
  part of the picture.

### Quick Memory
Opening a menu takes hundreds of small pieces of memory. Apple's firmware keeps its free pieces in one long list and
searches it from the start every time. Quick Memory adds an index, so the right piece is found at once. It picks the
same piece Apple's search would: only the searching is faster.

It works as soon as it's on. **Settings > General > Quick Memory** shows the speed on your iPod with and without it
(the page measures both when you open it), and a switch to go back to Apple's way.

In an emulator running the real firmware, the average delay after a button press went from 249 to 168 ms, and in
8 million searches it never picked a different piece than Apple's code. It has been on one iPod classic 6.5G since
23 December 2026 without a crash.

### Quick Covers
For a Cover Flow that shows grey notes for a second or more before the covers come.

iTunes and sync tools can leave the cover files in thousands of pieces on the disk. To get to a cover, Apple's firmware
goes from piece to piece, and for each one it searches the list of pieces from the start again. Twice the pieces means
about four times the wait. Quick Covers goes through the list once and ends in the same place.

**Settings > General > Quick Covers** shows how many pieces your cover file is in, the time for one jump through it
with and without the extension, and a switch.

| Cover file in (emulator, first cover to last) | Apple's way | Quick Covers |
|---|---|---|
| 1,586 pieces | 110 ms | 0.4 ms |
| 3,280 pieces | 476 ms | 0.8 ms |

- That is the time to **find** a cover. Reading it from the disk and drawing it take as long as before.
- **If your file is in a few pieces**, you won't notice a difference: something else makes your Cover Flow slow.
- It changes nothing on the disk: the pieces stay where they are.

### Folder Sync+
**Folder Sync** is the RevisionOS extension that lets you copy music to the iPod like a USB stick. You drop songs into
`Music` and playlists into `Playlists`, and the iPod adds them to its library by itself, covers included. Folder Sync+
is the same extension (0.1.2) with one problem fixed.

**The problem:** at every start and after every USB connection, Folder Sync reads all your music folders. If it can't
finish, for example because it can't read one folder or runs out of memory, it throws away the covers of every folder
it hadn't reached yet. At the next start it has to make them all again. With a big library that takes minutes, and the
iPod looks stuck. If you restart it because you think it froze, it starts over.

**What Folder Sync+ does:** it keeps the covers you already have when a sync can't finish. The next good sync picks up
from there.

| With 26 albums and one unreadable folder | Covers kept |
|---|---|
| Folder Sync 0.1.2 | 12 of 26 |
| **Folder Sync+ 0.1.3** | **26 of 26** |

**Is it for you?**
- **Yes**, if you use Folder Sync, above all with hundreds of albums, or if your iPod has ever sat on the sync screen
  for a long time remaking covers.
- **No**, if you only sync with iTunes, Finder or Revision Manager's music sync and don't use Folder Sync.

It doesn't make covers faster, and it doesn't repair whatever stopped the sync: Folder Sync's page in Settings shows
the reason next to Status.

**Installing:** it has the same name inside as the official Folder Sync, so it **replaces** it, and your songs, covers
and settings stay. Revision Manager shows the official one first, so choose the version from **this repository**, or
copy [`foldersync.rvx`](Extensions/foldersync.rvx) into `Revision/Extensions/` over the old one. To go back, install
the official Folder Sync again.

Changes for developers, and how it was tested: [`source/own/foldersync`](source/own/foldersync/README.md).

### Music Recap
In **December**, Music Recap appears in the main menu: a few pages about your year on the iPod (plays, top songs,
top artists, forgotten favourites). *(RepriseOS port.)* Changes in this version:
- It also counts plays the iPod hasn't merged into its library yet (the `Play Counts` file).
- Recap counts all plays the iPod knows about. If your library was rebuilt (a restore, or a sync tool that writes a
  fresh library), the old plays are gone from the iPod and Recap can't see them.

## Building from source
All the source is in [`source/`](source): `ports/` (the RepriseOS extensions, plus `compat/reprise_compat.h`, which
maps the RepriseOS 2.x SDK onto the RevisionOS 1.80 API, and `build_port.py`), `reprise-libs/` (RepriseOS's `dsp`
library and shared headers) and `own/` (our extensions).

You need **arm-none-eabi GCC 13.2** and Python 3.11+, and the RevisionOS SDK staged from
[aurelian-th/ipod-things](https://github.com/aurelian-th/ipod-things):
```sh
python source/stage.py <ipod-things>/source/firmware/core <sdk-dir> <toolchain>/bin/arm-none-eabi-
# a port (Surround and Bass Enhancement also need: --extra-src source/reprise-libs/dsp --define DSP_ARM_CASCADE)
python source/ports/build_port.py source/ports/<name> <sdk-dir> <out-dir> <toolchain>/bin/arm-none-eabi-
# one of ours
python source/own/<name>/build.py <sdk-dir> <out-dir> <toolchain>/bin/arm-none-eabi-
```
Music Recap has host tests: `python source/ports/music-recap/tests/run.py <RepriseOS rvx-sdk folder>` (needs a native gcc).

## Credits and licence
- Surround, Bass Enhancement, Sleep Timer and Music Recap: [RepriseOS extensions](https://github.com/RepriseOS/extensions)
  by the RepriseOS contributors, ported to RevisionOS here.
- Lyrics+: built on the Lyrics extension from [RevisionOS](https://github.com/aurelian-th/ipod-things) by 0xAu.
- Folder Sync+: Folder Sync from [RevisionOS](https://github.com/aurelian-th/ipod-things) by 0xAu, adapted there from
  IpodOS-Research, with one fix of ours. It includes JPEG code from Rockbox and ChaN's TJpgDec.
- Built against the RevisionOS SDK.

Everything here is **GPL-3.0-only**, like the projects it comes from: see [`COPYING`](COPYING). Not made or tested
by the RevisionOS or RepriseOS authors.
