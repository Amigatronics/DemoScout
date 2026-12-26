/* Piezas de plataforma de E-UAE para DemoScout: imagen a un bufer compartido, sin interfaz propia. GPL v2. */
#include "sysconfig.h"
#include "sysdeps.h"
#include "options.h"
#include "uae.h"
#include "memory.h"
#include "custom.h"
#include "events.h"
#include "xwin.h"
#include "drawing.h"
#include "inputdevice.h"
#include "gensound.h"
#include "audio.h"
#include "gui.h"
#include "keyboard.h"
#include "sounddep/sound.h"
#include "emu.h"
#include "plat.h"
struct EmuShare*es;
/* ---- imagen ---- */
static void nol(struct vidbuf_description*g,int l){}static void nob(struct vidbuf_description*g,int a,int b){}
/* La pantallita de DemoScout dice si la demo esta cargando o descomprimiendo, para que no parezca colgada. Una vez por segundo: si la
   imagen no cambia (se miran unos 1600 puntos), no hay sonido y la CPU no esta esperando, algo se esta preparando */
extern unsigned long emu_idle,emu_hdio;extern uae_u16 dmacon;static int still;
static void look(void){static uae_u32 old[1700];uae_u32*b=(uae_u32*)es->buf;long n=es->w*es->h,i;int k=0,d=0;for(i=0;i<n&&k<1700;i+=61,k++)if(old[k]!=b[i]){old[k]=b[i];d++;}if(d>12)still=0;}
extern int emu_motor(void);
static void busycheck(void){static int f,s;static unsigned long c0,i0,h0;unsigned long c,i,h;int v=0;still++;if(++f<50)return;f=0;c=(get_cycles()-c0)/CYCLE_UNIT;i=emu_idle-i0;h=emu_hdio-h0;c0=get_cycles();i0=emu_idle;h0=emu_hdio;
 if(still>=100&&!((dmacon&0x200)&&(dmacon&15))&&i<c/4)v=h>60000||(!es->hd&&emu_motor())?1:2;s=v?s+1:0;es->bsecs=s+1;es->busy=s>1?v:0;} /* dos segundos seguidos, para que no parpadee */
static void fin(struct vidbuf_description*g,int a,int b){look();plat_frame();}
static void clr(struct vidbuf_description*g){memset(es->buf,0,es->w*es->h*4);}
static int lk(struct vidbuf_description*g){return 1;}static void ulk(struct vidbuf_description*g){}
int graphics_setup(void){return 1;}
int graphics_init(void){gfxvidinfo.flush_line=nol;gfxvidinfo.flush_block=nob;gfxvidinfo.flush_screen=fin;gfxvidinfo.flush_clear_screen=clr;gfxvidinfo.lockscr=lk;gfxvidinfo.unlockscr=ulk;
 gfxvidinfo.bufmem=(uae_u8*)es->buf;gfxvidinfo.linemem=0;gfxvidinfo.emergmem=0;gfxvidinfo.rowbytes=es->w*4;gfxvidinfo.pixbytes=4;gfxvidinfo.width=es->w;gfxvidinfo.height=es->h;gfxvidinfo.maxblocklines=MAXBLOCKLINES_MAX;
 clr(0);alloc_colors64k(8,8,8,16,8,0,0,0,0,0);reset_drawing();return 1;}
int graphics_open(void){return 1;}void graphics_close(void){}void graphics_leave(void){}
void graphics_notify_state(int s){es->state=s==UAE_STATE_RUNNING?1:es->state;}
int is_fullscreen(void){return 0;}int is_vsync(void){return 0;}void toggle_fullscreen(void){}void toggle_mousegrab(void){}
int check_prefs_changed_gfx(void){return 0;}int debuggable(void){return 0;}int mousehack_allowed(void){return 0;}void LED(int o){}void screenshot(int m){}
int getcapslockstate(void){return 0;}void setcapslockstate(int s){}
void gfx_default_options(struct uae_prefs*p){}void gfx_save_options(FILE*f,const struct uae_prefs*p){}int gfx_parse_option(struct uae_prefs*p,const char*o,const char*v){return 0;}
/* ---- una vez por imagen: entrada, salida y aviso ---- */
void handle_events(void){static int l,r;
 if(es->quit){uae_quit();return;}
 if(es->lmb!=l){l=es->lmb;setmousebuttonstate(0,0,l);}if(es->rmb!=r){r=es->rmb;setmousebuttonstate(0,1,r);}
 if(es->mdx||es->mdy){setmousestate(0,0,es->mdx,0);setmousestate(0,1,es->mdy,0);es->mdx=es->mdy=0;}
 while(es->kout!=es->kin){int k=es->key[es->kout&15];es->kout++;inputdevice_do_keyboard(k&127,!(k&128));}
 busycheck();plat_tick();}
/* ---- raton y teclado ---- */
static int one(void){return 1;}static void nul(void){}static int acq(unsigned int n,int f){return n==0;}static void una(unsigned int n){}static unsigned int num1(void){return 1;}static const char*nm(unsigned int n){return "DemoScout";}
static unsigned int wn(unsigned int m){return 5;}static int wf(unsigned int m,int t){return t==IDEV_WIDGET_BUTTON?2:t==IDEV_WIDGET_AXIS?0:-1;}
static int wt(unsigned int m,unsigned int n,char*name,uae_u32*c){if(name)strcpy(name,"x");return n<2?IDEV_WIDGET_AXIS:IDEV_WIDGET_BUTTON;}
struct inputdevice_functions inputdevicefunc_mouse={one,nul,acq,una,nul,num1,nm,wn,wt,wf};
static unsigned int kn(unsigned int m){return 0;}static int kt(unsigned int m,unsigned int n,char*a,uae_u32*c){return 0;}static int kf(unsigned int m,int t){return 0;}
struct inputdevice_functions inputdevicefunc_keyboard={one,nul,acq,una,nul,num1,nm,kn,kt,kf};
void input_get_default_mouse(struct uae_input_device*u){u[0].eventid[ID_AXIS_OFFSET+0][0]=INPUTEVENT_MOUSE1_HORIZ;u[0].eventid[ID_AXIS_OFFSET+1][0]=INPUTEVENT_MOUSE1_VERT;u[0].eventid[ID_BUTTON_OFFSET+0][0]=INPUTEVENT_JOY1_FIRE_BUTTON;u[0].eventid[ID_BUTTON_OFFSET+1][0]=INPUTEVENT_JOY1_2ND_BUTTON;u[0].enabled=1;}
void toggle_inhibit_frame(int b);
/* ---- sonido ---- */
uae_u16 sndbuffer[4096],*sndbufpt=sndbuffer,*sndbufend=sndbuffer+1024;
int setup_sound(void){sound_available=1;return 1;}
int init_sound(void){obtainedfreq=currprefs.sound_freq;if(!plat_openaudio(currprefs.sound_freq))return 0;sndbufpt=sndbuffer;sndbufend=sndbuffer+(currprefs.sound_freq/50)*2;sample_handler=currprefs.sound_stereo?sample16s_handler:sample16_handler;return 1;}
void emu_flushsound(void){plat_audio((short*)sndbuffer,sndbufpt-sndbuffer);sndbufpt=sndbuffer;}
extern void (*sample_prehandler)(unsigned long);extern void (*sample_handler)(void);
/* check_prefs_changed_audio elige la mezcla segun sound_interpol en cada imagen: hay que cambiarlo ahi */
void emu_cheapsound(int on){currprefs.sound_interpol=changed_prefs.sound_interpol=on?0:3;check_prefs_changed_audio();}
void close_sound(void){plat_closeaudio();}void reset_sound(void){}void pause_sound(void){}void resume_sound(void){}void sound_volume(int d){}
void audio_default_options(struct uae_prefs*p){}void audio_save_options(FILE*f,const struct uae_prefs*p){}int audio_parse_option(struct uae_prefs*p,const char*o,const char*v){return 0;}
/* ---- interfaz: no hay ---- */
unsigned int gui_ledstate;void gui_init(int c,char**v){}int gui_open(void){return -1;}int gui_update(void){return 0;}void gui_exit(void){}void gui_led(int l,int o){}void gui_handle_events(void){}void gui_filename(int n,const char*s){}void gui_fps(int f,int i){es->fps=f;}void gui_hd_led(int l){}void gui_cd_led(int l){}void gui_display(int s){}void gui_notify_state(int s){}
void gui_message(const char*f,...){va_list a;va_start(a,f);vsnprintf(es->err,160,f,a);va_end(a);plat_log(es->err);}int gui_message_multibutton(int fl,const char*f,...){return 0;}
/* ---- registro ---- */
void write_log(const char*f,...){char b[600];va_list a;va_start(a,f);vsnprintf(b,600,f,a);va_end(a);plat_log(b);}
void set_logfile(const char*f){}void console_out(const char*f,...){}void console_flush(void){}int console_get(char*b,int n){return -1;}void f_out(void*o,const char*f,...){}
/* ---- opciones ---- */
void target_save_options(FILE*f,const struct uae_prefs*p){}int target_parse_option(struct uae_prefs*p,const char*o,const char*v){return 0;}void target_default_options(struct uae_prefs*p){}
void machdep_init(void){}void machdep_default_options(struct uae_prefs*p){}void machdep_save_options(FILE*f,const struct uae_prefs*p){}int machdep_parse_option(struct uae_prefs*p,const char*o,const char*v){return 0;}
void setup_brkhandler(void){}
static void opt(const char*s){char b[600];strcpy(b,s);cfgfile_parse_line(&currprefs,b,0);}
void emu_options(void){char b[600];int a=es->model==1;
 sprintf(b,"kickstart_rom_file=%s",es->rom);opt(b);sprintf(b,"floppy0=%s",es->disk);opt(b);opt("floppy1=");opt("nr_floppies=1");
 opt(a?"cpu_type=68ec020":"cpu_type=68000");opt(a?"chipset=aga":"chipset=ecs_agnus");opt(a?"chipmem_size=4":"chipmem_size=1");opt(a?"bogomem_size=0":"bogomem_size=2");if(es->hd&&(a||!es->small)){if(!a)opt("chipmem_size=2");opt(a?"fastmem_size=8":"fastmem_size=4");}else opt("fastmem_size=0");
 opt("cpu_compatible=false");opt("cpu_speed=real");opt("immediate_blits=false");opt("collision_level=playfields");opt("ntsc=false");opt("floppy_speed=100");
 opt("sound_output=normal");opt("sound_channels=stereo");opt("sound_frequency=27710");opt("sound_interpol=sinc");opt("sound_stereo_separation=0");opt("sound_stereo_mixing_delay=0");
 sprintf(b,"gfx_width=%ld",es->w);opt(b);sprintf(b,"gfx_height=%ld",es->h);opt(b);opt("gfx_lores=true");opt("gfx_linemode=none");opt("gfx_center_horizontal=none");opt("gfx_center_vertical=none");opt("gfx_correct_aspect=false");
 sprintf(b,"gfx_framerate=%ld",es->skip+1);opt(b);opt("use_gui=no");opt("joyport0=mouse");opt("joyport1=none");opt("show_leds=false");}
/* ---- piezas que no usamos ---- */
int serial_init(void){return 1;}void serial_exit(void){}void serial_dtr_off(void){}void serial_check_irq(void){}void serial_uartbreak(int v){}void serial_hsynchandler(void){}
uae_u16 SERDATR(void){return 0x3000;}void SERPER(uae_u16 w){}void SERDAT(uae_u16 w){}uae_u8 serial_readstatus(void){return 0;}uae_u8 serial_writestatus(uae_u8 a,uae_u8 b){return 0;}
uae_u8 *rtarea;
