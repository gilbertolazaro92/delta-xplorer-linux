"""Rasteriza DejaVu Sans Mono a glifos de 8x16. Solo herramienta de desarrollo."""
from PIL import Image,ImageFont,ImageDraw
from pathlib import Path
r=Path(__file__).resolve().parents[1];font=ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf',12,layout_engine=ImageFont.Layout.BASIC);out=[]
for code in range(32,256):
 im=Image.new('L',(8,16));ImageDraw.Draw(im).text((0,0),chr(code) if code<127 or code>159 else ' ',font=font,fill=255)
 out.extend(sum((1<<x) for x in range(8) if im.getpixel((x,y))>=100) for y in range(16))
(r/'src/font_data.hpp').write_text('// Glifos rasterizados DejaVu Sans Mono; véase assets/LICENSE-font.txt\nstatic const unsigned char fontRows[]={'+','.join(map(str,out))+'};\n')
