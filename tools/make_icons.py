#!/usr/bin/env python3
"""Generate Seal Notes app icons (86/108/128 px PNG) without external deps.

Draws a stylised seal head on a rounded deep-sea background, supersampled 4x.
Run: python3 tools/make_icons.py
"""
import os
import struct
import zlib

SS = 4  # supersampling factor

BG_TOP = (16, 74, 110)      # deep sea blue
BG_BOTTOM = (8, 42, 66)
SEAL = (232, 238, 245)       # light seal
SEAL_DARK = (120, 140, 160)
NOSE = (40, 50, 60)


def lerp(a, b, t):
    return tuple(int(a[i] + (b[i] - a[i]) * t) for i in range(3))


def rounded_rect(px, py, x0, y0, x1, y1, r):
    """True if point inside rounded rect."""
    if x0 + r <= px <= x1 - r or y0 + r <= py <= y1 - r:
        return x0 <= px <= x1 and y0 <= py <= y1
    cx = min(max(px, x0 + r), x1 - r)
    cy = min(max(py, y0 + r), y1 - r)
    return (px - cx) ** 2 + (py - cy) ** 2 <= r * r


def circle(px, py, cx, cy, r):
    return (px - cx) ** 2 + (py - cy) ** 2 <= r * r


def ellipse(px, py, cx, cy, rx, ry):
    return ((px - cx) / rx) ** 2 + ((py - cy) / ry) ** 2 <= 1.0


def render(size):
    S = size * SS
    margin = S * 0.06
    r = S * 0.22
    cx = S / 2.0
    head_cy = S * 0.44
    head_r = S * 0.26
    body_cy = S * 0.98
    body_rx = S * 0.34
    body_ry = S * 0.30
    ear_r = S * 0.055
    eye_r = S * 0.028
    eye_dx = S * 0.10
    eye_dy = S * 0.03
    nose_r = S * 0.035
    whisker_r = S * 0.012

    rows = []
    for y in range(S):
        row = bytearray()
        row.append(0)  # filter type 0
        t = y / S
        bg = lerp(BG_TOP, BG_BOTTOM, t)
        for x in range(S):
            if not rounded_rect(x, y, margin, margin, S - margin, S - margin, r):
                row += bytes((0, 0, 0, 0))
                continue
            px = x + 0.5
            py = y + 0.5
            color = bg
            alpha = 255
            # body
            if ellipse(px, py, cx, body_cy, body_rx, body_ry):
                color = SEAL
            # head
            if circle(px, py, cx, head_cy, head_r):
                color = SEAL
            # ears
            if circle(px, py, cx - head_r * 0.75, head_cy - head_r * 0.75, ear_r) or \
               circle(px, py, cx + head_r * 0.75, head_cy - head_r * 0.75, ear_r):
                color = SEAL_DARK
            # eyes
            if circle(px, py, cx - eye_dx, head_cy - eye_dy, eye_r) or \
               circle(px, py, cx + eye_dx, head_cy - eye_dy, eye_r):
                color = NOSE
            # nose
            if circle(px, py, cx, head_cy + head_r * 0.28, nose_r):
                color = NOSE
            # whiskers
            for sgn in (-1, 1):
                for k in range(3):
                    wx = cx + sgn * (head_r * 0.30 + k * S * 0.045)
                    wy = head_cy + head_r * 0.22 + (k - 1) * S * 0.035
                    if circle(px, py, wx, wy, whisker_r):
                        color = SEAL_DARK
            row += bytes((color[0], color[1], color[2], alpha))
        rows.append(bytes(row))

    # downsample
    raw = b"".join(rows)
    out = bytearray()
    for y in range(size):
        out.append(0)
        for x in range(size):
            acc = [0, 0, 0, 0]
            for dy in range(SS):
                base = (y * SS + dy) * (S * 4 + 1) + 1 + x * SS * 4
                for dx in range(SS):
                    o = base + dx * 4
                    for c in range(4):
                        acc[c] += raw[o + c]
            n = SS * SS
            out += bytes((acc[0] // n, acc[1] // n, acc[2] // n, acc[3] // n))
    return bytes(out), S


def write_png(path, size, raw, S):
    def chunk(tag, data):
        c = struct.pack(">I", len(data)) + tag + data
        return c + struct.pack(">I", zlib.crc32(tag + data) & 0xFFFFFFFF)

    ihdr = struct.pack(">IIBBBBB", size, size, 8, 6, 0, 0, 0)
    png = b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", ihdr) + \
        chunk(b"IDAT", zlib.compress(raw, 9)) + chunk(b"IEND", b"")
    with open(path, "wb") as f:
        f.write(png)


def main():
    root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    for size in (86, 108, 128):
        d = os.path.join(root, "icons", "%dx%d" % (size, size))
        os.makedirs(d, exist_ok=True)
        raw, S = render(size)
        path = os.path.join(d, "harbour-sealnotes.png")
        write_png(path, size, raw, S)
        print("wrote", path)


if __name__ == "__main__":
    main()
