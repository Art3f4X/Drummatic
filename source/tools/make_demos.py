#!/usr/bin/env python3
"""The landing page's demos (web/landing/): the firmware's own sound and screen, out of the host simulator
(tests/sim_landing.c). Per kit: <kit>.mp3, <kit>.png (64 screens, 8 x 8) and demos.json (the loop's times, the key lights).
Needs numpy, Pillow, lameenc and a C compiler (cc, or `pip install ziglang`).
    python tools/make_demos.py          (run in source/)"""
import json, shutil, subprocess, sys
from pathlib import Path
sys.path.insert(0, "tools")
import build, lameenc
import numpy as np
from PIL import Image

#        kit bank bpm patterns
DEMOS = {"sds": (0, 2, 118, (0, 0, 1, 2), "80S POP"), "latin": (1, 1, 104, (16, 16, 17, 50), "SAMBA"),
         "drums": (2, 0, 122, (4, 4, 5, 6), "HOUSE"), "fm": (3, 3, 112, (36, 36, 37, 38), "FUTURE FUNK")}
PAD = 0.25                                              # s before and after the loop (the mp3 coder's edges)
out, site = Path("build/demos"), Path("web/landing")
gen = out / "gen"
gen.mkdir(parents=True, exist_ok=True)
site.mkdir(parents=True, exist_ok=True)
build.GEN = gen.resolve()
build.generate()
km = Path("firmware/hal/fm1_input.h").read_text().split("static const int8_t FM1_KEYMAP")[1]
(gen / "sim_keymap.h").write_text("static const int8_t FM1_KEYMAP" + km[:km.index("};") + 2] + "\n")
cc = [shutil.which("cc")] if shutil.which("cc") else [sys.executable, "-m", "ziglang", "cc"]
exe = out / "demo.exe"
subprocess.check_call(cc + ["-O2", "-w", f"-I{gen}", "-Ifirmware/src", "-Itests", '-DFELUCCA_VERSION="DRUM-DEV"',
                            "-o", str(exe), "tests/sim_landing.c"])
info = {}
for name, (kit, bank, bpm, pats, title) in DEMOS.items():
    r = json.loads(subprocess.check_output([str(exe.resolve()), str(kit), str(bank), str(bpm), *map(str, pats), str(out / name)]))
    fs = r["fs"]
    pcm = np.fromfile(out / f"{name}.pcm", np.float32).reshape(-1, 2)
    pad = int(PAD * fs)
    cut = pcm[r["first"] - pad:r["end"] + pad]
    peak = float(np.abs(cut).max())
    e = lameenc.Encoder()
    e.set_bit_rate(128); e.set_in_sample_rate(fs); e.set_channels(2); e.set_quality(2); e.silence()
    mp3 = e.encode((cut * (0.89 / peak) * 32767).astype(np.int16).tobytes()) + e.flush()
    (site / f"{name}.mp3").write_bytes(mp3)
    fr = np.fromfile(out / f"{name}.rgb", np.uint8).reshape(-1, 240, 240, 3)
    assert len(fr) == 64 == len(r["leds"]), (len(fr), len(r["leds"]))
    sheet = fr.reshape(8, 8, 240, 240, 3).transpose(0, 2, 1, 3, 4).reshape(1920, 1920, 3)
    im = Image.fromarray(sheet)
    im.quantize(32, dither=Image.Dither.NONE).save(site / f"{name}.png", optimize=True)
    loop = 64 * r["step"] / fs                       # (seen only every half buffer: the count is the exact one)
    info[name] = {"title": title, "bpm": bpm, "start": PAD, "loop": round(loop, 5), "leds": r["leds"]}
    print(name, "peak", round(peak, 3), "rms", round(float(np.sqrt((cut ** 2).mean())), 4), "loop", round(loop, 4),
          "expected", round(64 * r["step"] / fs, 4), "mp3", len(mp3), "png", (site / f"{name}.png").stat().st_size)
(site / "demos.json").write_text(json.dumps(info, separators=(",", ":")) + "\n")
