extern uae_u16 *sndbufpt,*sndbufend;extern uae_u16 sndbuffer[];extern void emu_flushsound(void);
STATIC_INLINE void check_sound_buffers(void){if(sndbufpt>=sndbufend)emu_flushsound();}
#define HAVE_STEREO_SUPPORT
#define AUDIO_NAME "demoscout"
#define PUT_SOUND_BYTE(b) do{}while(0)
#define PUT_SOUND_WORD(b) do{*sndbufpt++=(b);}while(0)
#define PUT_SOUND_BYTE_LEFT(b) PUT_SOUND_BYTE(b)
#define PUT_SOUND_WORD_LEFT(b) PUT_SOUND_WORD(b)
#define PUT_SOUND_BYTE_RIGHT(b) PUT_SOUND_BYTE(b)
#define PUT_SOUND_WORD_RIGHT(b) PUT_SOUND_WORD(b)
#define PUT_SOUND_WORD_MONO(b) PUT_SOUND_WORD_LEFT(b)
#define SOUND16_BASE_VAL 0
#define SOUND8_BASE_VAL 128
#define DEFAULT_SOUND_BITS 16
#define DEFAULT_SOUND_FREQ 22050
#define DEFAULT_SOUND_LATENCY 100
#define UNSUPPORTED_OPTION_b
