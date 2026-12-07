from PIL import Image, ImageDraw
from pathlib import Path
import os
os.chdir(Path(__file__).resolve().parents[1] / "data")
im=Image.new('RGB',(384,256)); d=ImageDraw.Draw(im)
for y in range(256):
 for x in range(384):
  im.putpixel((x,y),(int(35+110*x/383),int(70+115*y/255),int(160+50*x/383)))
d.rectangle((18,20,175,119),fill=(235,221,165))
for y in range(28,112,6):
 for x in range(26,168,6):
  if (x//6+y//6)%2: d.rectangle((x,y,x+5,y+5),fill=(35,53,75))
d.ellipse((220,24,345,149),fill=(237,144,56)); d.ellipse((250,54,315,119),fill=(49,97,145))
d.rectangle((18,166,366,229),fill=(34,60,76))
for x in range(25,365,5): d.line((x,173,x,221),fill=(239,237,214),width=1)
d.text((200,151),'ALI / MPI / RK2',fill=(255,255,255),font_size=19)
im.save('original.png')
with open('original.ppm','w') as f:
 f.write('P3\n# Original test image: Kabiyev Ali\n384 256\n255\n')
 for y in range(im.height): f.write(' '.join(str(v) for x in range(im.width) for v in im.getpixel((x,y)))+'\n')
