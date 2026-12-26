B=${B:?set B to the bin/linux folder of vscode-amiga-debug}; export PATH=$PATH:$B/opt/bin
OPT=${OPT:--O2}; MD=${MD:-md-ds}; rm -rf m68/mdinc; mkdir -p m68/mdinc; ln -sfn ../../src/$MD m68/mdinc/machdep
F="-fsigned-char -m68020 $OPT -nostdlib -ffreestanding -fomit-frame-pointer -fno-builtin -fno-tree-loop-distribute-patterns -w -fpermissive -std=gnu89 -fcommon -fno-strict-aliasing -DHAVE_CONFIG_H -DCPUEMU_0 -DCPUEMU_5 -DAGA -DNO_MAIN_IN_MAIN_C -DREGPARAM= -DDEMOSCOUT68 -DOS_WITHOUT_MEMORY_MANAGEMENT -Im68/gen -Im68/mdinc -Im68/inc -Igen -Iinc -Isrc/include -Isrc -Isrc/dms -I."
O=${O:-o68}; mkdir -p $O; rm -f $O/*.err
# si ha cambiado alguna cabecera se recompila todo: mezclar objetos viejos y nuevos descoloca struct regstruct (ARTE se colgaba por eso)
[ -f $O/astart.o ] && [ -n "$(find src/$MD src/include inc m68/inc gen68 src/*.h emu.h plat.h -name '*.h' -newer $O/astart.o 2>/dev/null | head -1)" ] && rm -f $O/*.o
grep -v "hostemu" list | sed "s,gen/cpuemu_,gen68/cpuemu_," > list68; echo "minilibc.c minilibc" >> list68
xargs -P2 -L1 sh -c 'test '$O'/$1.o -nt $0 || m68k-amiga-elf-gcc '"$F"' -c $0 -o '$O'/$1.o 2> '$O'/$1.err || echo FALLA $1' < list68
m68k-amiga-elf-gcc -m68020 -O2 -Wa,--register-prefix-optional -fsigned-char -nostdlib -ffreestanding -fomit-frame-pointer -fno-builtin -w -fpermissive -I. -c amiemu.c -o $O/amiemu.o || exit 1
m68k-amiga-elf-as -mcpu=68020 --register-prefix-optional start68.s -o $O/astart.o
L="$O/astart.o $(ls $O/*.o | grep -v astart)"
m68k-amiga-elf-gcc -m68020 -nostdlib -Wl,--emit-relocs,-Ttext=0 $L -o $O/emu.elf 2>&1 | grep -o "undefined reference to .*\|multiple def.*" | sort | uniq -c
$B/elf2hunk $O/emu.elf DemoUAE; ls -l DemoUAE; m68k-amiga-elf-objdump -t $O/emu.elf | grep " _start$"
