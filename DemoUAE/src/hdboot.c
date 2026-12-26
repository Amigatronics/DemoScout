/* DemoScout: disco duro virtual. Una placa Zorro II con su propio dispositivo ("dshd.device"), que arranca sola desde Kickstart 1.3.
   El disco es una imagen AmigaDOS que DemoScout prepara en memoria (es->hd); lo que escriba la demo se pierde al terminar. GPL v2. */
#include "sysconfig.h"
#include "sysdeps.h"
#include "options.h"
#include "uae.h"
#include "memory.h"
#include "custom.h"
#include "newcpu.h"
#include "emu.h"
#include "hdrom.h"
extern struct EmuShare *es;
extern void write_log (const char *, ...);
static uae_u8 hb[65536];
static uaecptr base;
unsigned long emu_hdio;
#define P4(a,v) do_put_mem_long ((uae_u32 *)(hb + (a)), (v))
#define P2(a,v) do_put_mem_word ((uae_u16 *)(hb + (a)), (v))

static void hd_io (uaecptr r)
{
    unsigned int cmd = get_word (r + 28);
    uae_u32 len = get_long (r + 36), dat = get_long (r + 40), off = get_long (r + 44), size = es->hdblocks * 512ul, act = 0, i;
    int err = 0;
    uae_u8 *d;

    switch (cmd) {
     case 2: case 3: case 11:
	if ((off & 511) || (len & 511) || off > size || len > size - off) {
	    err = -4;
	    break;
	}
	d = (uae_u8 *)es->hd + off;
	if (valid_address (dat, len) && !(dat & 1)) {
	    uae_u8 *m = get_real_address (dat);
	    if (cmd == 2)
		memcpy (m, d, len);
	    else
		memcpy (d, m, len);
	} else if (cmd == 2)
	    for (i = 0; i < len; i++)
		put_byte (dat + i, d[i]);
	else
	    for (i = 0; i < len; i++)
		d[i] = get_byte (dat + i);
	act = len;
	emu_hdio += len;
	break;
     case 1: case 4: case 5: case 9: case 10: case 12: case 13: case 14: case 15: case 20: case 21:
	break;
     case 18:
	act = 1;
	break;
     case 19:
	act = es->hdblocks / 32;
	break;
     case 22:				/* TD_GETGEOMETRY */
	put_long (dat, 512);
	put_long (dat + 4, es->hdblocks);
	put_long (dat + 8, es->hdblocks / 32);
	put_long (dat + 12, 32);
	put_long (dat + 16, 1);
	put_long (dat + 20, 32);
	put_long (dat + 24, 1);
	put_long (dat + 28, 0);
	act = 32;
	break;
     default:
	err = -3;
    }
    put_long (r + 32, act);
    put_byte (r + 31, err);
}

static uae_u32 REGPARAM2 hd_lget (uaecptr a) { return do_get_mem_long ((uae_u32 *)(hb + (a & 0xfffe))); }
static uae_u32 REGPARAM2 hd_wget (uaecptr a) { return do_get_mem_word ((uae_u16 *)(hb + (a & 0xfffe))); }
static uae_u32 REGPARAM2 hd_bget (uaecptr a) { return hb[a & 0xffff]; }
static void REGPARAM2 hd_lput (uaecptr a, uae_u32 v)
{
    a &= 0xfffe;
    if (a == 0x9000)
	hd_io (v);
    else if (a < 0xfffe)
	P4 (a, v);
}
static void REGPARAM2 hd_wput (uaecptr a, uae_u32 v)
{
    /* el 68000 escribe los largos en dos mitades segun la instruccion: se juntan */
    a &= 0xfffe;
    P2 (a, v);
    if (a == 0x9002)
	hd_io (do_get_mem_long ((uae_u32 *)(hb + 0x9000)));
}
static void REGPARAM2 hd_bput (uaecptr a, uae_u32 v) { hb[a & 0xffff] = v; }
static int REGPARAM2 hd_check (uaecptr a, uae_u32 n) { return (a & 0xffff) + n <= 65536; }
static uae_u8 *REGPARAM2 hd_xlate (uaecptr a) { return hb + (a & 0xffff); }
static addrbank hd_bank = { hd_lget, hd_wget, hd_bget, hd_lput, hd_wput, hd_bput, hd_xlate, hd_check, NULL };

int hd_present (void) { return es->hd != 0 && es->hdblocks > 0; }

/* la cabecera de autoconfiguracion la escribe expansion.c; aqui, la zona de diagnostico */
void hd_diag (uae_u8 *e)
{
    static const uae_u8 d[] = { 0x90, 0, 2, 0, 1, 0, 1, 6 };
    memcpy (e + 0x1000, d, sizeof d);
}

void hd_map (uaecptr b)
{
    static const uae_u32 env[] = { 16, 128, 0, 1, 1, 32, 2, 0, 0, 0, 0, 50, 1, 0x7fffffff, 0xfffffffe, 10, 0x444f5300 };
    static const uae_u16 vec[] = { 0x14, 0x10, 0x10, 0x10, 0x0c, 0x08 };
    unsigned int i;

    base = b;
    memset (hb, 0, sizeof hb);
    hd_diag (hb);
    memcpy (hb + 0x2000, hdrom, sizeof hdrom);
    P2 (0x1100, 0x4ef9); P4 (0x1102, b + 0x2000);
    P2 (0x1106, 0x4ef9); P4 (0x1108, b + 0x2004);
    strcpy ((char *)hb + 0x2600, "dshd.device");
    strcpy ((char *)hb + 0x2610, "DH0");
    /* dispositivo: base en 0x2424, saltos justo debajo: Open -6, Close -12, Expunge -18, nada -24, BeginIO -30, AbortIO -36 */
    {
	static const uae_u16 off[] = { 0x08, 0x0c, 0x10, 0x10, 0x14, 0x10 };
	for (i = 0; i < 6; i++) {
	    P2 (0x2424 - 6 * (i + 1), 0x4ef9);
	    P4 (0x2424 - 6 * (i + 1) + 2, b + 0x2000 + off[i]);
	}
    }
    hb[0x2424 + 8] = 3; P4 (0x2424 + 10, b + 0x2600); hb[0x2424 + 14] = 6;
    P2 (0x2424 + 16, 36); P2 (0x2424 + 18, 34); P2 (0x2424 + 20, 34); P2 (0x2424 + 22, 1); P4 (0x2424 + 24, b + 0x2600);
    /* BootNode: tipo NT_BOOTNODE y prioridad por encima de la disquetera */
    hb[0x2480 + 8] = 16; hb[0x2480 + 9] = 10;
    P4 (0x2500, b + 0x2610); P4 (0x2504, b + 0x2600);
    for (i = 0; i < 17; i++)
	P4 (0x2510 + i * 4, env[i]);
    P4 (0x2510 + 10 * 4, es->hdblocks / 32 - 1);
    if (es->model == 0)
	P4 (0x2510 + 11 * 4, es->small ? 5 : 20);
    map_banks (&hd_bank, b >> 16, 1, 0);
    write_log ("hard disk board at %lx, %ld blocks\n", (long)b, (long)es->hdblocks);
}
