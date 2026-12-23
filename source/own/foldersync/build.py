# Builds Folder Sync+ without make: python build.py <sdk> <out> <toolchain prefix>
import subprocess, sys, os
from pathlib import Path
src = Path(__file__).resolve().parent; sdk = Path(sys.argv[1]).resolve(); out = Path(sys.argv[2]).resolve(); pre = sys.argv[3]
api = [l.split(":=")[1].strip() for l in open(sdk/"rv_firmware.mk") if l.startswith("RV_API")][0]
fwid = [l.split(":=")[1].strip() for l in open(sdk/"rv_firmware.mk") if l.startswith("RV_FIRMWARE_ID")][0]
CC = pre + "gcc"
CFLAGS = ["-mcpu=arm926ej-s","-mthumb","-mthumb-interwork","-mlong-calls","-Os","-std=c11","-ffreestanding","-fno-builtin",
          "-fno-common","-fno-pic","-fno-jump-tables","-fno-unwind-tables","-fno-asynchronous-unwind-tables","-Wall","-Wextra",
          "-Werror","-Wno-missing-field-initializers",f"-I{sdk}"]
ARM = [f for f in CFLAGS if f != "-mthumb"] + ["-marm","-fno-optimize-sibling-calls"]
LD = ["-nostdlib",f"-Wl,-T,{sdk/'rvx.lds'}","-Wl,--emit-relocs","-Wl,--gc-sections","-Wl,--pic-veneer","-Wl,--use-blx",
      f"-Wl,--just-symbols={sdk/'osos-2.0.5.ld'}","-lgcc"]
def run(c, cwd=None):
    r = subprocess.run([str(x) for x in c], cwd=cwd, capture_output=True, text=True)
    if r.returncode: print(" ".join(map(str,c))); print(r.stdout, r.stderr); sys.exit(1)
    return r.stdout
out.mkdir(parents=True, exist_ok=True)
objs = []
for f in ["main.c"]:
    o = out/("main_"+f+".o"); run([CC,*CFLAGS,"-c",src/f,"-o",o]); objs.append(o)
for f in "sync_bridge.c path_hooks.c lfn_fix.c art_hooks.c artdb.c cover.c rbjpeg.c tjpgd.c dither565.c".split():
    o = out/("arm_"+f+".o"); run([CC,*ARM,"-c",src/f,"-o",o]); objs.append(o)
for f in "rv_libc.c rv_math.c rv_canvas.c rv_audio.c".split():
    o = out/("sdk_"+f+".o"); run([CC,*CFLAGS,"-ffunction-sections","-fdata-sections","-fno-tree-loop-distribute-patterns","-c",sdk/f,"-o",o]); objs.append(o)
elf = out/"main.elf"
run([CC,*CFLAGS,*objs,*LD,f"-Wl,-Map,{out/'main.map'}","-o",elf])
assets = sorted((src/"assets").glob("*"))
print(run([sys.executable, sdk/"rvx-pack", out/"foldersync.rvx", src/"manifest.toml", elf, "--prefix", pre,
           "--api", api, "--firmware", fwid], cwd=src))
print("built", out/"foldersync.rvx", os.path.getsize(out/"foldersync.rvx"))
