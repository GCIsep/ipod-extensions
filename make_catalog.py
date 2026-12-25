# Writes catalog.json (RevisionOS Revision Manager catalog, schema 1) from Extensions/*.rvx and their manifests.
#   python make_catalog.py [--base https://gcisep.github.io/ipod-extensions]
#   python make_catalog.py --public --base https://gcisep.github.io/ipod-extensions   (the GitHub copy: no Genius,
#     wording without the PC sync; export_github.py runs it in the GitHub folder)
# Keeps each extension's earlier versions in "versions" (read back from the current catalog.json), newest first.
import argparse, datetime, hashlib, json, os, tomllib
from pathlib import Path

HERE = Path(__file__).resolve().parent
ap = argparse.ArgumentParser()
ap.add_argument("--base", default="https://gcisep.github.io/ipod-extensions")
ap.add_argument("--public", action="store_true", help="the public GitHub catalog")
a = ap.parse_args()
base = a.base.rstrip("/")

# where each .rvx's manifest lives (ports: the RevisionOS manifest build_port.py wrote; own: the source)
MANIFESTS = {
    "surround": "source/ports/surround/manifest.revisionos.toml",
    "bass-enhancement": "source/ports/bass-enhancement/manifest.revisionos.toml",
    "sleep-timer": "source/ports/sleep-timer/manifest.revisionos.toml",
    "no-standby-clock": "source/own/no-standby-clock/manifest.toml",
    "soft-hold": "source/own/soft-hold/manifest.toml",
    "search-covers": "source/own/search-covers/manifest.toml",
    "now-playing-cover": "source/own/now-playing-cover/manifest.toml",
    "subtitle-language": "source/own/subtitle-language/manifest.toml",
    "lyrics-plus": "source/own/lyrics-plus/manifest.toml",
    "video-resume": "source/own/video-resume/manifest.toml",
    "music-recap": "source/ports/music-recap/manifest.revisionos.toml",
    "song-stats": "source/own/song-stats/manifest.toml",
    "random-album": "source/own/random-album/manifest.toml",
    "long-resume": "source/own/long-resume/manifest.toml",
    "battery-stats": "source/own/battery-stats/manifest.toml",
    "quick-memory": "source/own/quick-memory/manifest.toml",
    "quick-covers": "source/own/quick-covers/manifest.toml",
    "foldersync": "source/own/foldersync/manifest.toml",
}
CHANGELOG = {   # what's new in the current version, shown by Revision Manager
    "quick-covers": "First version: covers come much sooner in Cover Flow when the cover files lie in many pieces on the disk (iTunes and sync tools leave them like that). Settings > General > Quick Covers shows how many pieces, the time per jump with and without it, and a switch.",
    "quick-memory": "First version: menus open sooner, because free memory is found at once instead of by searching a long list. Settings > General > Quick Memory switches it on and off and shows how fast memory requests are with and without it.",
    "foldersync": "0.1.3: RevisionOS Folder Sync 0.1.2 with a safer cover list. When reading your music stopped halfway, 0.1.2 threw away the covers of every folder it had not reached yet and made them all again at the next start, which can take many minutes with a big library. This version keeps them. Songs, playlists and covers work as before. Not yet tested on a real iPod.",
    "song-stats": "0.4.6: in Now Playing, center-click past Shuffle and the title, artist and album lines show the song's stats (12 plays · 1 h 12 min / Played yesterday / Added 4 Mar 25 · 3 skips); center again, Menu, another song or 15 s brings the song back. Debug logs off.",
    "surround": "0.2.1: rebuilt with the editor fix from Bass Enhancement 0.2.1 (no change you can hear or see).",
    "bass-enhancement": "0.2.1: a short Menu press now leaves the Bass Enhancement screen (before, only holding Menu did).",
    "sleep-timer": "Ported from RepriseOS Sleep Timer 0.2.0 to RevisionOS API 1.80; minutes left on the Off row (no status-bar indicators in 1.80).",
    "no-standby-clock": "Keeps Now Playing instead of the standby clock while music plays.",
    "music-recap": "0.2.7-rv: the Minecraft playlist's artists (C418, Lena Raine, Aaron Cherof, Amos Roddy, Kumi Tanioka, fingerspit) are the sleep artists; While You Slept counts them together. 0.2.6-rv: a default sleep list until the PC sync sends one. 0.2.5-rv: sleep artists are kept out of your totals, top songs and top artists and get their own page, While You Slept (the PC sync writes the list); fixes a crash (it could use up the iPod's memory); counts the plays waiting in the iPod's Play Counts file too.",
    "video-resume": "0.3.0: Next Episode: near the end of a TV episode that is the last thing playing, the show's next episode is added after it, so it plays on. The screen now stays lit while a video plays (it went dark mid-movie). 0.2.0: Videos > Continue Watching lists the movies and episodes you stopped halfway, newest first, with the time left; Select plays one from where you stopped. Positions also go to Jellyfin at the next PC sync.",
    "random-album": "First version: Random Album in the main menu plays a random album start to finish (no singles, never the same album twice in a row).",
    "long-resume": "First version: music tracks of 20 minutes or more continue where you stopped them.",
    "battery-stats": "First version: Settings > Battery shows the charge, about how long it lasts at your drain, the time and charge since unplugged, and the last full charge.",
    "lyrics-plus": "RevisionOS Lyrics 0.3.1 plus a timing nudge: on the lyrics screen hold Select, turn the wheel (0.1 s steps), press Select to save. Saved per song; the PC sync writes it into the .lrc. Turn the stock Lyrics off.",
    "search-covers": "0.1.0: Music > Search shows the cover of each song and album instead of Apple's icons.",
    "now-playing-cover": "0.1.0: the main menu's Now Playing row shows the playing song's cover instead of a music note.",
    "subtitle-language": "0.1.0: choose which subtitles to show when a video has more than one language (Videos > Subtitles).",
    "soft-hold": "0.2.0: a padlock shows in the status bar while it is locked. 0.1.1: fixes a crash when Play/Pause was held while the iPod was leaving disk mode (it now waits until the screens are back). 0.1.0: hold Play/Pause to lock or unlock the click wheel (for a broken Hold switch); holding Play/Pause no longer turns the iPod off.",
}

PUBLIC_CHANGELOG = {   # --public: the same news without our PC sync (not published)
    "music-recap": "0.2.7-rv (RepriseOS Music Recap 0.2.2 on RevisionOS 1.80): also counts the plays waiting in the "
                   "iPod's Play Counts file; stops caching before the iPod runs out of memory.",
    "video-resume": "0.3.0: Next Episode: near the end of a TV episode that is the last thing playing, the show's "
                    "next episode is added after it, so it plays on. The screen now stays lit while a video plays "
                    "(it went dark mid-movie). 0.2.0: Videos > Continue Watching lists the movies and episodes you "
                    "stopped halfway, newest first, with the time left. 0.1.0: movies and TV episodes continue where "
                    "you stopped them (5 s back).",
    "lyrics-plus": "RevisionOS Lyrics 0.3.1 plus a timing nudge: on the lyrics screen hold Select, turn the wheel "
                   "(0.1 s steps), press Select to save. Saved per song on the iPod. Turn the stock Lyrics off.",
}
if a.public:
    CHANGELOG.update(PUBLIC_CHANGELOG)
REPO = "GCIsep/ipod-extensions" if a.public else "Gameclash/ipod-extensions"
SOURCE = "https://github.com/GCIsep/ipod-extensions" if a.public else f"{base}/source.zip"

PUBLIC_SKIP = {"genius",          # needs our PC side, which isn't published
               "sleep-music",     # our playlist and PC sync
               "smart-ratings",   # until tested on the iPod
               "playlist-add", "fix-list", "get-album", "sync-report",    # need our PC sync
               "focus-timer", "calculator", "unit-converter", "playlist-covers", "split-artists"}    # untested yet
old = {}
if (HERE / "catalog.json").exists():
    old = {e["id"]: e for e in json.loads((HERE / "catalog.json").read_text(encoding="utf-8")).get("extensions", [])}
today = datetime.date.today().isoformat()
exts, news = [], []
for rvx in sorted((HERE / "Extensions").glob("*.rvx")):
    ext_id = rvx.stem
    if a.public and ext_id in PUBLIC_SKIP:
        continue
    man = tomllib.loads((HERE / MANIFESTS[ext_id]).read_text(encoding="utf-8"))
    data = rvx.read_bytes()
    rel = f"Extensions/{rvx.name}"
    cur = {"version": man["version"], "date": today, "changelog": CHANGELOG.get(ext_id, ""), "api": man["api"],
           "file": rel, "bytes": len(data), "sha256": hashlib.sha256(data).hexdigest(), "url": f"{base}/{rel}"}
    prev = old.get(ext_id, {})
    versions = [v for v in prev.get("versions", []) if v["version"] != cur["version"]]
    same = next((v for v in prev.get("versions", []) if v["version"] == cur["version"] and v["sha256"] == cur["sha256"]), None)
    if same:
        cur["date"] = same.get("date", today)
    elif prev.get("version") != cur["version"] or prev.get("sha256") != cur["sha256"]:
        news.append({"id": ext_id, "title": f"{man['name']} {man['version']}", "summary": cur["changelog"],
                     "version": man["version"]})
    exts.append({"id": ext_id, "name": man["name"], "type": man.get("type", "utility"), "version": man["version"],
                 "author": man.get("author", ""), "note": man.get("note", ""), "stability": man.get("stability", "beta"),
                 "models": ["classic7g"], "api": man["api"], "default_enabled": False, "requires_custom_core": False,
                 "description": man["description"], "changelog": cur["changelog"], "file": rel, "bytes": cur["bytes"],
                 "sha256": cur["sha256"], "url": cur["url"], "versions": [cur, *versions],
                 "source_repo": REPO, "source_url": SOURCE})

# games, from Games/: ours (source/own/games, made by its build.py) and the free ones of games.toml (fetch_games.py);
# not in the public catalog
games = []
if not a.public and (HERE / "games.toml").exists():
    import plistlib
    had = json.loads((HERE / "catalog.json").read_text(encoding="utf-8")).get("games", []) if old else []
    dates = {(g["id"], g["version"]): g["versions"][0]["date"] for g in had}
    ours = {f.parent.name: tomllib.loads(f.read_text(encoding="utf-8")) for f in sorted((HERE / "source/own/games").glob("*/game.toml"))}
    for gid, g in [*ours.items(), *tomllib.loads((HERE / "games.toml").read_text(encoding="utf-8")).items()]:
        d = HERE / "Games" / gid
        if not (d / "Manifest.plist").exists():
            print(f"  {gid}: not in Games/, left out (run fetch_games.py or source/own/games/build.py)")
            continue
        ver = plistlib.loads((d / "Manifest.plist").read_bytes())["Version"]
        files = [{"name": f.relative_to(d).as_posix(), "path": f"Games/{gid}/{f.relative_to(d).as_posix()}",
                  "bytes": f.stat().st_size, "sha256": hashlib.sha256(f.read_bytes()).hexdigest(),
                  "url": f"{base}/Games/{gid}/{f.relative_to(d).as_posix()}"} for f in sorted(d.rglob("*")) if f.is_file()]
        size, change = sum(f["bytes"] for f in files), g.get("changelog") or f"Free game ({g['licence']}). Source: {g['source']}"
        games.append({"id": gid, "folder": gid, "kind": "game", "name": g["name"], "version": ver,
                      "author": g.get("author", "Gameclash"),
                      "note": "", "description": g["description"], "changelog": change, "total_bytes": size, "files": files,
                      "versions": [{"version": ver, "date": dates.get((gid, ver), today), "changelog": change, "total_bytes": size,
                                    "files": files}], "source_repo": REPO if gid in ours else "RepriseOS/homebrew",
                      "source_url": g.get("source", SOURCE)})

catalog = {
    "schema": 1, "repo": REPO, "repo_name": "Gameclash iPod extensions",
    "repo_description": "RepriseOS extensions ported to RevisionOS 1.80, plus our own"
                        + ("." if a.public else " (Genius, No Standby Clock)."),
    "maintainer": "Gameclash", "website": base, "branch": "main",
    "backbone_disclaimer": "Built for RevisionOS 1.80 (API 1.x). Turn new extensions on in Settings > Extensions. "
                           "If one misbehaves, hold Previous at boot to start with extensions off.",
    "custom_build_notice": "", "whats_new": news, "categories": [
        {"id": "audio", "label": "Audio", "description": "Sound effects."},
        {"id": "media", "label": "Media", "description": "Playback and library."},
        {"id": "customization", "label": "Customization", "description": "Look and behaviour."},
        {"id": "utility", "label": "Utility", "description": "Conveniences."}],
    "extensions": exts, "games": games, "apps": [],
}
# the complete source as one zip (the web host lists no folders): source/, COPYING, README.md, build scripts
import zipfile
with zipfile.ZipFile(HERE / "source.zip", "w", zipfile.ZIP_DEFLATED) as z:
    for f in sorted([*(HERE / "source").rglob("*"), HERE / "COPYING", HERE / "README.md", HERE / "make_catalog.py"]):
        if f.is_file():
            z.write(f, f.relative_to(HERE).as_posix())
(HERE / "catalog.json").write_text(json.dumps(catalog, indent=1, ensure_ascii=False) + "\n", encoding="utf-8")
print(f"catalog.json: {len(exts)} extensions, {len(news)} new/updated, {len(games)} games")
for e in exts:
    print(f"  {e['id']:18} {e['version']:10} {e['bytes']:6} B  {e['sha256'][:12]}")
