#!/usr/bin/env python3
"""The tutorial's screenshots (TUTORIAL.md): the firmware's own screen code in the host simulator (tests/sim_host.h),
driven by tests/sim_shots.c, written to source/docs/img/*.png (2x). Needs a C compiler: cc, or `pip install ziglang`.
    python tools/make_screenshots.py          (run in source/)"""
import glob, os, shutil, subprocess, sys
from pathlib import Path
sys.path.insert(0, "tools")
import build
from PIL import Image

out = Path("build/shots")
gen = out / "gen"
gen.mkdir(parents=True, exist_ok=True)
build.GEN = gen.resolve()
build.generate()
km = Path("firmware/hal/fm1_input.h").read_text().split("static const int8_t FM1_KEYMAP")[1]
(gen / "sim_keymap.h").write_text("static const int8_t FM1_KEYMAP" + km[:km.index("};") + 2] + "\n")
cc = [shutil.which("cc")] if shutil.which("cc") else [sys.executable, "-m", "ziglang", "cc"]
exe = out / "shots.exe"
subprocess.check_call(cc + ["-O1", "-w", f"-I{gen}", "-Ifirmware/src", "-Itests", '-DFELUCCA_VERSION="DRUM-DEV"',
                            "-o", str(exe), "tests/sim_shots.c"])
for f in glob.glob(str(out / "*.ppm")):
    os.remove(f)
subprocess.check_call([str(exe.resolve())])
for f in glob.glob(str(out / "*.ppm")):
    im = Image.open(f)
    if Path(f).stem == "boot":
        im = im.crop((0, 94, 240, 146))                # the start screen: the band only, not the black around it
    im.resize((im.width * 2, im.height * 2), Image.NEAREST).save(f"docs/img/{Path(f).stem}.png", optimize=True)
print("docs/img: done")
