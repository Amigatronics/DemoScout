from PIL import Image
i=Image.open('kofi_big.png').convert('RGB').resize((111,28),Image.LANCZOS)
for x in range(111):
    for y in range(28):
        if (x<6 or x>104) and (y<6 or y>21): i.putpixel((x,y),(255,102,51))
q=i.quantize(64,dither=0);p=q.getpalette()[:192];p+=[0]*(192-len(p))
open('kofi.h','w').write('/* boton de Ko-fi de amigatronics.com */\n#define KW 111\n#define KH 28\nstatic const u32 kpal[64]={'+','.join('0x%02x%02x%02x'%tuple(p[k*3:k*3+3]) for k in range(64))+'};\nstatic const u8 kpix[KW*KH]={'+','.join(map(str,q.tobytes()))+'};\n')
