extern struct EmuShare*es;void plat_tick(void);void plat_log(const char*);int plat_openaudio(int f);void plat_audio(short*s,int n);void plat_closeaudio(void);void emu_options(void);
void plat_frame(void);
