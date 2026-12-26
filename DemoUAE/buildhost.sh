F="-O2 -g -w -std=gnu89 -fcommon -fno-strict-aliasing -DHAVE_CONFIG_H -DCPUEMU_0 -DCPUEMU_5 -DAGA -DNO_MAIN_IN_MAIN_C -DREGPARAM= -DOS_WITHOUT_MEMORY_MANAGEMENT -Ihgen -Igen -Iinc -Isrc/include -Isrc -Isrc/dms -I."
mkdir -p oh; rm -f oh/*.err
L="main newcpu memory events custom cia blitter keybuf expansion zfile cfgfile inputdevice gfxutil audio sinctable drawing disk crc32 unzip hotkeys misc missing readcpu"
for f in $L; do echo "src/$f.c $f"; done > list; for f in cpudefs cpuemu_0 cpuemu_5 cpustbl blitfunc blittable; do echo "gen/$f.c $f"; done >> list; echo "src/jd-none/joystick.c joystick" >> list; for f in src/dms/*.c; do echo "$f dms_$(basename $f .c)"; done >> list; echo "zstub.c zstub" >> list; echo "plat.c plat" >> list; echo "hostemu.c hostemu" >> list
xargs -P2 -L1 sh -c 'test oh/$1.o -nt $0 || gcc '"$F"' -c $0 -o oh/$1.o 2> oh/$1.err || echo FALLA $1' < list
gcc -o hostemu oh/*.o -lm 2>&1 | grep -o "undefined reference to .*\|multiple def.*" | sort | uniq -c | sort -rn | head -60
