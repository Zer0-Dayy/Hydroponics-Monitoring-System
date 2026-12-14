"""Generate PNG and ICO icons from assets/source-icon.webp using Pillow.

Run from the app directory with python tools/make_icon.py.
"""

from pathlib import Path

from PIL import Image

ROOT = Path(__file__).resolve().parent.parent
ASSETS = ROOT / "assets"
MARGIN = 0.02          # transparent border, fraction of the side
HAZE_ALPHA = 12        # below this a pixel is compression noise, made fully transparent
OPAQUE_ALPHA = 245     # at or above this a pixel is solid (the WebP stores 253-254)


def cleaned(image: Image.Image) -> Image.Image:
    alpha = image.getchannel("A").point(lambda a: 0 if a < HAZE_ALPHA else 255 if a >= OPAQUE_ALPHA else a)
    out = image.copy()
    out.putalpha(alpha)
    return out


def squared(image: Image.Image) -> Image.Image:
    ring = image.crop(image.getchannel("A").getbbox())
    side = round(max(ring.size) / (1 - 2 * MARGIN))
    canvas = Image.new("RGBA", (side, side), (0, 0, 0, 0))
    canvas.paste(ring, ((side - ring.width) // 2, (side - ring.height) // 2))
    return canvas


def main() -> None:
    icon = squared(cleaned(Image.open(ASSETS / "source-icon.webp").convert("RGBA")))
    big = icon.resize((512, 512), Image.LANCZOS)
    big.save(ASSETS / "AppIcon.png")
    for size in (48, 128, 256):
        icon.resize((size, size), Image.LANCZOS).save(ASSETS / f"AppIcon-{size}.png")
    big.save(ASSETS / "AppIcon.ico", sizes=[(s, s) for s in (16, 24, 32, 48, 64, 128, 256)])
    print(f"icons written to {ASSETS}")


if __name__ == "__main__":
    main()
