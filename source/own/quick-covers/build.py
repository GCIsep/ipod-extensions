# Builds this folder's extension (<id>.rvx, id from manifest.toml) like the SDK's rv.mk (no make on this PC).
#   python build.py <staged sdk dir> <out dir> <toolchain prefix, e.g. C:/.../bin/arm-none-eabi->
# Stage the SDK first with ..\stage.py <ipod-things>/source/firmware/core <sdk dir> <prefix>.
import os, subprocess, sys
from pathlib import Path

src = Path(__file__).resolve().parent
sdk, out, pre = Path(sys.argv[1]), Path(sys.argv[2]), sys.argv[3]
extra = sys.argv[4:]      # e.g. -DCHECK
mk = open(sdk / "rv_firmware.mk").read().splitlines()
api = [l.split(":=")[1].strip() for l in mk if l.startswith("RV_API")][0]
fwid = [l.split(":=")[1].strip() for l in mk if l.startswith("RV_FIRMWARE_ID")][0]
CC = pre + "gcc"
CFLAGS = ["-mcpu=arm926ej-s", "-mthumb", "-mthumb-interwork", "-mlong-calls", "-Os", "-std=c11", "-ffreestanding",
          "-fno-builtin", "-fno-common", "-fno-pic", "-fno-jump-tables", "-fno-unwind-tables",
          "-fno-asynchronous-unwind-tables", "-Wall", "-Wextra", "-Werror", "-Wno-missing-field-initializers",
          f"-I{sdk}"]
LD = ["-nostdlib", f"-Wl,-T,{sdk / 'rvx.lds'}", "-Wl,--emit-relocs", "-Wl,--gc-sections", "-Wl,--pic-veneer",
      "-Wl,--use-blx", f"-Wl,--just-symbols={sdk / 'osos-2.0.5.ld'}", "-lgcc"]


def run(c, cwd=None):
    r = subprocess.run([str(x) for x in c], cwd=cwd, capture_output=True, text=True)
    if r.returncode:
        print(" ".join(map(str, c)))
        print(r.stdout, r.stderr)
        sys.exit(1)
    return r.stdout


out.mkdir(parents=True, exist_ok=True)
objs = [out / "main.o"]
run([CC, *CFLAGS, *extra, "-c", src / "main.c", "-o", objs[0]])
for f in ["rv_libc.c"]:
    o = out / ("sdk_" + f + ".o")
    run([CC, *CFLAGS, "-ffunction-sections", "-fdata-sections", "-fno-tree-loop-distribute-patterns", "-c",
         sdk / f, "-o", o])
    objs.append(o)
elf = out / "main.elf"
run([CC, *CFLAGS, *objs, *LD, f"-Wl,-Map,{out / 'main.map'}", "-o", elf])
ext_id = [l.split("=", 1)[1].strip().strip('"') for l in open(src / "manifest.toml", encoding="utf-8")
          if l.split("=")[0].strip() == "id"][0]
rvx = out / f"{ext_id}.rvx"
print(run([sys.executable, sdk / "rvx-pack", rvx, src / "manifest.toml", elf, "--prefix", pre,
           "--api", api, "--firmware", fwid], cwd=src))
print("built", rvx, os.path.getsize(rvx))
