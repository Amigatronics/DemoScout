/* Lo que comparten DemoScout y su emulador (basado en E-UAE, GPL). Los dos son m68k y estan en la misma maquina. */
#ifndef EMU_H
#define EMU_H
#define EMU_W 360
#define EMU_H_ 284
struct EmuShare{
 unsigned long magic;            /* 'DEMU' */
 volatile long quit;             /* DemoScout: 1 = terminar */
 volatile long state;            /* emulador: 0 arrancando, 1 en marcha, 2 terminado, 3 error */
 volatile unsigned long frame;   /* sube con cada imagen lista */
 unsigned int*buf;long w,h;      /* imagen 0RGB, la reserva DemoScout */
 volatile long lmb,rmb,mdx,mdy;  /* entrada: raton */
 volatile long key[16],kin,kout; /* cola de teclas, codigo Amiga | 0x80 al soltar */
 volatile long skip;             /* imagenes que se saltan entre dos dibujadas */
 volatile long led,fps;
 volatile long mute;
 long model;                     /* 0 = A500 (1.3, 512+512K), 1 = A1200 */
 char rom[256],disk[256],err[160];
 void*task;long sig;             /* a quien avisar */
 volatile long idle;             /* tanto por ciento del tiempo que le sobra al emulador */
 volatile long sound;            /* DemoScout pide: 0 = Paula, 1 = AHI. El emulador pone 2 cuando ya suena por AHI y -1 si no ha podido ser */
 void*hd;long hdblocks;          /* disco duro virtual: imagen AmigaDOS en memoria, en bloques de 512 (multiplo de 32), o 0 si se arranca de disquete */
 long small;                     /* con hd: 1 = programa suelto, el A500 lleva solo sus 512+512 KB de siempre */
 char log[80];                   /* fichero donde el emulador va anotando como rinde la demo, o vacio */
 volatile long busy,bsecs;       /* imagen quieta, sin sonido y la CPU trabajando: 1 = cargando, 2 = descomprimiendo o calculando; y los segundos que lleva */
};
#endif
