set -e
B=${B:?set B to the bin/linux folder of vscode-amiga-debug}; SDK=${SDK:?set SDK to the AmiSSL Developer/include folder}; export PATH=$PATH:$B/opt/bin
F="-Wa,--register-prefix-optional -funsigned-char -m68020 -O2 -nostdlib -ffreestanding -fomit-frame-pointer -fno-builtin -fno-tree-loop-distribute-patterns -fno-reorder-functions -w -fpermissive -idirafter stub -idirafter dmsinc -idirafter $SDK"
m68k-amiga-elf-as -mcpu=68020 --register-prefix-optional start.s -o start.o
O=; for n in amiga util draw arc img pouet ui mkadf upd ahi undms mkhd xpk; do m68k-amiga-elf-gcc $F -c $n.c -o $n.o; O="$O $n.o"; done
m68k-amiga-elf-gcc $F -Wl,--emit-relocs,-Ttext=0 start.o $O -o ds.elf
m68k-amiga-elf-objdump -t ds.elf | grep " _start$"; $B/elf2hunk ds.elf DemoScout; ls -l DemoScout
