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
| [Software Hold](#software-hold) | Hold Play/Pause to lock the click wheel, for a broken Hold switch | Tested on hardware |
| [Video Resume](#video-resume) | Movies and TV episodes continue where you stopped, plus a Continue Watching list | Tested on hardware (Continue Watching: **new, not yet tested**) |
| [Lyrics+](#lyrics) | RevisionOS Lyrics with a timing nudge per song | Tested on hardware |
| [Song Stats](#song-stats) | Plays, last played, date added and skips, right in Now Playing | Tested on hardware |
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
- While it's on, holding Play/Pause **no longer turns the iPod off**. The iPod still goes to sleep by itself when
  it's paused or idle.

### Video Resume
Movies and TV episodes continue where you stopped them, 5 seconds back. If you watched to the last minute, the next
play starts from the beginning. It saves positions every 30 seconds, on pause and when you change video, in
`Revision/Data/Extensions/video-resume/positions.txt`. Only movies, TV shows and rentals of 3 minutes or more;
music videos and podcasts are left alone.

**Continue Watching** (Videos menu): the videos you stopped halfway, most recently watched first, with the
show and the time left. Select one and it plays from where you stopped.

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
- Built against the RevisionOS SDK.

Everything here is **GPL-3.0-only**, like the projects it comes from: see [`COPYING`](COPYING). Not made or tested
by the RevisionOS or RepriseOS authors.
