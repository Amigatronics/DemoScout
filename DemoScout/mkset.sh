# genera dsset.h (programa AmigaDOS) a partir de dsset.s
m68k-amiga-elf-as -m68000 dsset.s -o dsset.o && m68k-amiga-elf-ld --oformat binary -Ttext=0 -e 0 dsset.o -o dsset.bin && python3 -c "
import struct
b=open('dsset.bin','rb').read();b+=b'\0'*(-len(b)%4);n=len(b)//4
x=struct.pack('>8I',0x3f3,0,1,0,0,n,0x3e9,n)+b+struct.pack('>I',0x3f2)
open('dsset.h','w').write('/* generado de dsset.s con mkset.sh */\nstatic const u8 dsset[]={'+','.join(map(str,x))+'};\n')"; rm -f dsset.o dsset.bin
