#!/usr/bin/python3
"""Render text into a 128x32 SSD1306 page-ordered bitmap (C array) + a scaled preview PNG."""
import sys
from PIL import Image, ImageDraw, ImageFont

text, font_path, out_c, out_png = sys.argv[1:5]
W, H = 128, 32

# largest font size whose ink box fits the screen with a 1px margin
for size in range(40, 8, -1):
    font = ImageFont.truetype(font_path, size)
    l, t, r, b = font.getbbox(text)
    if r - l <= W - 2 and b - t <= H - 2:
        break

img = Image.new('1', (W, H), 0)
ImageDraw.Draw(img).text(((W - (r - l)) // 2 - l, (H - (b - t)) // 2 - t), text, font=font, fill=1)

px = img.load()
data = []
for page in range(H // 8):
    for x in range(W):
        data.append(sum(1 << bit for bit in range(8) if px[x, page * 8 + bit]))

rows = [', '.join(f'0x{v:02x}' for v in data[i:i + 16]) for i in range(0, len(data), 16)]
open(out_c, 'w').write(',\n'.join('        ' + r for r in rows) + '\n')
img.convert('L').resize((W * 4, H * 4), Image.NEAREST).save(out_png)
print(f'font size {size}, {len(data)} bytes')
