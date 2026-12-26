#!/usr/bin/env python3
"""No GPS location in pictures. Takes files and folders; the picture itself is not re-compressed.

  python source/tools/strip_gps.py <photo or folder> ...            removes the location (needs `pip install piexif`)
  python source/tools/strip_gps.py --check <photo or folder> ...    only looks: exit code 1 if one has a location
"""
import os, sys
from pathlib import Path
from PIL import Image

EXT = {".jpg", ".jpeg", ".png", ".webp", ".tif", ".tiff", ".heic"}


def located(p):
    if b"GPSL" in p.read_bytes():                        # XMP: exif:GPSLatitude / GPSLongitude
        return True
    if p.suffix.lower() == ".heic":
        return True                                      # Pillow can't read it: never let it pass unseen
    with Image.open(p) as im:
        return bool(dict(im.getexif().get_ifd(0x8825)))


def strip(p):
    import piexif
    st = p.stat()
    if p.suffix.lower() in (".jpg", ".jpeg"):
        ex = piexif.load(str(p))
        ex["GPS"] = {}
        piexif.insert(piexif.dump(ex), str(p))           # the Exif block only: the pixels stay as they are
        os.utime(p, (st.st_atime, st.st_mtime))
    return not located(p)


check, bad, seen = "--check" in sys.argv, 0, 0
for a in [x for x in sys.argv[1:] if x != "--check"]:
    a = Path(a)
    for p in sorted(a.rglob("*")) if a.is_dir() else [a]:
        if p.suffix.lower() not in EXT or not p.is_file():
            continue
        seen += 1
        if located(p):
            if check or not strip(p):
                bad += 1
                print("HAS A LOCATION:", p)
            else:
                print("location removed:", p)
print(f"{seen} pictures, {bad} with a location")
sys.exit(1 if bad else 0)
