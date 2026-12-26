# genera src/hdrom.h a partir de hd/rom.s
cd "$(dirname "$0")/.."; m68k-amiga-elf-as -m68000 hd/rom.s -o hd/rom.o && m68k-amiga-elf-ld --oformat binary -Ttext=0 -e 0 hd/rom.o -o hd/rom.bin && python3 -c "
b=open('hd/rom.bin','rb').read()
open('src/hdrom.h','w').write('/* generado de hd/rom.s con hd/mk.sh */\nstatic const uae_u8 hdrom[] = {'+','.join(map(str,b))+'};\n')"
