"""Draws res/icon.ico from scratch (own artwork, nothing from the game or the film): a crosshair on a dark steel plate with a glowing red lens.
Usage: python3 tools/make_icon.py res/icon.ico [preview.png]   (needs Pillow)"""
import sys
from PIL import Image, ImageChops, ImageDraw, ImageFilter
N = 1024
def box(r): return (512 - r, 512 - r, 512 + r, 512 + r)
def draw(small):
    im = Image.new('RGBA', (N, N), (0, 0, 0, 0)); plate = Image.new('L', (N, N), 0)
    ImageDraw.Draw(plate).rounded_rectangle((24, 24, 1000, 1000), 190, fill=255)
    steel = Image.linear_gradient('L').resize((N, N)); steel = Image.merge('RGBA', [steel.point(lambda v, a=a, b=b: a + (b - a) * v // 255) for a, b in ((86, 24), (96, 28), (112, 36))] + [Image.new('L', (N, N), 255)])
    im.paste(steel, (0, 0), plate); d = ImageDraw.Draw(im)
    d.rounded_rectangle((24, 24, 1000, 1000), 190, outline=(12, 14, 18, 255), width=26)
    if not small:
        d.rounded_rectangle((54, 54, 970, 970), 164, outline=(150, 162, 180, 255), width=8)
        for x in (150, 874):
            for y in (150, 874): d.ellipse((x - 34, y - 34, x + 34, y + 34), fill=(150, 160, 176, 255), outline=(20, 22, 28, 255), width=8); d.line((x - 20, y - 20, x + 20, y + 20), fill=(40, 44, 52, 255), width=12)
    r = 330 if small else 318
    glow = Image.new('RGBA', (N, N), (0, 0, 0, 0)); ImageDraw.Draw(glow).ellipse(box(250), fill=(255, 30, 16, 210)); glow = glow.filter(ImageFilter.GaussianBlur(90)); glow.putalpha(ImageChops.multiply(glow.getchannel('A'), plate)); im = Image.alpha_composite(im, glow); d = ImageDraw.Draw(im)
    d.ellipse(box(190), fill=(26, 6, 8, 255)); d.ellipse(box(160), fill=(150, 12, 10, 255)); d.ellipse(box(120), fill=(236, 40, 24, 255)); d.ellipse(box(66), fill=(255, 176, 120, 255))
    white, w = (240, 244, 250, 255), 74 if small else 34
    d.ellipse(box(r), outline=white, width=w)
    a, b = (r - 60, 450) if small else (r - 96, 446)
    for x, y in ((1, 0), (-1, 0), (0, 1), (0, -1)): d.line((512 + x * a, 512 + y * a, 512 + x * b, 512 + y * b), fill=white, width=w)
    return im
sizes = [16, 20, 24, 32, 40, 48, 64, 128, 256]; big, tiny = draw(False), draw(True)
ims = [(tiny if s < 40 else big).resize((s, s), Image.LANCZOS) for s in sizes]
ims[-1].save(sys.argv[1], format='ICO', sizes=[(s, s) for s in sizes], append_images=ims[:-1])
if len(sys.argv) > 2:
    c = Image.new('RGB', (700, 270), (240, 240, 240)); ImageDraw.Draw(c).rectangle((350, 0, 700, 270), fill=(30, 32, 38)); c.paste(ims[-1], (5, 5), ims[-1]); x = 355
    for i in ims[:-2]: c.paste(i, (x, 20), i); x += i.width + 8
    for n, X in ((0, 360), (3, 530)): z = ims[n].resize((160, 160), 0); c.paste(z, (X, 100), z)
    c.save(sys.argv[2])
