"""Génère icon.jpg (256x256) : une petite treemap « coussin » avec le nom de l'application.

Usage : python tools/make_icon.py [chemin_sortie]
Nécessite Pillow. Le résultat est versionné ; ce script sert à le régénérer.
"""
import math
import sys
from pathlib import Path

from PIL import Image, ImageDraw, ImageFont

SIZE = 256
BAND = 64  # bandeau du bas pour le titre
BG = (24, 24, 28)

# Mêmes teintes que la palette de la treemap (treemap.cpp / titles.cpp)
BLOCKS = [
    (0.36, (215, 80, 150)),   # contenus Nintendo
    (0.20, (230, 95, 60)),    # nsp
    (0.14, (80, 160, 245)),   # nro
    (0.10, (100, 200, 100)),  # images
    (0.08, (205, 175, 75)),   # archives
    (0.06, (175, 120, 225)),  # audio
    (0.04, (50, 185, 175)),   # vidéos
    (0.02, (165, 165, 170)),  # texte
]


def squarify(sizes, x, y, w, h):
    """Disposition squarified (même algorithme que l'application)."""
    total = sum(sizes)
    scale = w * h / total
    out, i = [], 0
    while i < len(sizes):
        side = min(w, h)
        j, row, worst_prev = i, 0.0, float("inf")
        while j < len(sizes):
            a = sizes[j] * scale
            s = row + a
            worst = max(side * side * sizes[i] * scale / (s * s), s * s / (side * side * a))
            if j > i and worst > worst_prev:
                break
            worst_prev, row, j = worst, s, j + 1
        thick = row / side
        pos = y if w >= h else x
        for k in range(i, j):
            length = sizes[k] * scale / thick
            out.append((x, pos, thick, length) if w >= h else (pos, y, length, thick))
            pos += length
        if w >= h:
            x, w = x + thick, w - thick
        else:
            y, h = y + thick, h - thick
        i = j
    return out


def cushion(img, rect, color):
    """Ombrage coussin d'un rectangle (une seule bosse parabolique)."""
    x, y, w, h = rect
    px = img.load()
    lx, ly, lz = -0.09759, -0.19518, 0.97590
    x0, y0, x1, y1 = int(round(x)), int(round(y)), int(round(x + w)), int(round(y + h))
    for py in range(y0, y1 - 1):
        for pxx in range(x0, x1 - 1):
            # Dérivées de z = 4·hgt·(u - u²) sur [0, 1]
            u = (pxx + 0.5 - x) / w
            v = (py + 0.5 - y) / h
            nx = -(0.9 * 4 * (1 - 2 * u)) / w * 40
            ny = -(0.9 * 4 * (1 - 2 * v)) / h * 40
            cosa = (nx * lx + ny * ly + lz) / math.sqrt(nx * nx + ny * ny + 1)
            lum = 0.20 + 0.95 * max(cosa, 0.0)
            px[pxx, py] = tuple(min(255, int(c * lum)) for c in color)


def load_font(size):
    for name in ("segoeuib.ttf", "arialbd.ttf", "DejaVuSans-Bold.ttf"):
        for base in (Path("C:/Windows/Fonts"), Path("/usr/share/fonts/truetype/dejavu")):
            p = base / name
            if p.exists():
                return ImageFont.truetype(str(p), size)
    return ImageFont.load_default()


def main():
    out = Path(sys.argv[1]) if len(sys.argv) > 1 else Path(__file__).resolve().parent.parent / "icon.jpg"
    img = Image.new("RGB", (SIZE, SIZE), BG)
    m = 10
    rects = squarify([b[0] for b in BLOCKS], m, m, SIZE - 2 * m, SIZE - BAND - m)
    for rect, (_, color) in zip(rects, BLOCKS):
        cushion(img, rect, color)

    draw = ImageDraw.Draw(img)
    font = load_font(40)
    text = "NXTree"
    bbox = draw.textbbox((0, 0), text, font=font)
    tw, th = bbox[2] - bbox[0], bbox[3] - bbox[1]
    draw.text(((SIZE - tw) / 2 - bbox[0], SIZE - BAND + (BAND - th) / 2 - bbox[1] - 2), text,
              font=font, fill=(235, 235, 240))
    img.save(out, "JPEG", quality=92)
    print(f"Icône écrite : {out}")


if __name__ == "__main__":
    main()
