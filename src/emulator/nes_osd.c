#include <stdint.h>
#include <stddef.h>
#include <noftypes.h>
#include <bitmap.h>
#include <event.h>
#include <nes.h>
#include <nesinput.h>
#include <osd.h>
#include <vid_drv.h>
#include "framebuffer.h"
#include "nes_osd.h"
#define NES_WIDTH 256
#define NES_HEIGHT 224
#define NES_RENDER_BYTES ((NES_WIDTH+16)*240)
static const uint8_t *g_rom_data;
static uint32_t g_rom_size;
static uint8_t g_buttons,g_previous_buttons;
static uint8_t g_indexed[NES_WIDTH*NES_HEIGHT];
static uint8_t g_render_memory[NES_RENDER_BYTES];
static uint8_t g_driver_memory[NES_WIDTH*NES_HEIGHT];
static bitmap_t *g_driver_bitmap;
static uint32_t g_palette_rgb[256];
static uint16_t g_palette_rgb565[256];
static void (*g_audio_callback)(void *,int);
static int16_t g_audio_scratch[1024];
static int driver_init(int width,int height){
 if(width!=NES_WIDTH||height>NES_HEIGHT||height<=0||!fb_is_ready())return -1;
 g_driver_bitmap=bmp_createhw(g_driver_memory,NES_WIDTH,NES_HEIGHT,NES_WIDTH);
 return g_driver_bitmap?0:-1;
}
static void driver_shutdown(void){}
static int driver_set_mode(int width,int height){return(width==NES_WIDTH&&height<=NES_HEIGHT)?0:-1;}
static void driver_palette(rgb_t *p){
 if(!p)return;
 for(unsigned int i=0;i<256;i++){
  uint32_t r=(uint32_t)p[i].r&255u,g=(uint32_t)p[i].g&255u,b=(uint32_t)p[i].b&255u;
  g_palette_rgb[i]=(r<<16)|(g<<8)|b;
  g_palette_rgb565[i]=(uint16_t)(((r>>3)<<11)|((g>>2)<<5)|(b>>3));
 }
}
static void driver_clear(uint8_t color){for(unsigned int i=0;i<sizeof(g_driver_memory);i++)g_driver_memory[i]=color;}
static bitmap_t *driver_lock(void){return g_driver_bitmap;}
static void driver_unlock(int n,rect_t *r){(void)n;(void)r;}
static void driver_blit(bitmap_t *primary,int n,rect_t *r){
 (void)n;(void)r;
 if(!primary||!primary->line[0])return;
 for(unsigned int y=0;y<NES_HEIGHT;y++){
  const uint8_t *src=primary->line[y];uint8_t *dst=g_indexed+y*NES_WIDTH;
  for(unsigned int x=0;x<NES_WIDTH;x++)dst[x]=src[x];
 }
 fb_blit_indexed(g_indexed,NES_WIDTH,NES_WIDTH,NES_HEIGHT,g_palette_rgb);
}
static viddriver_t g_driver={
 "Emulator-OS framebuffer",driver_init,driver_shutdown,driver_set_mode,
 driver_palette,driver_clear,driver_lock,driver_unlock,driver_blit,false
};
int nes_osd_set_rom(const void *data,uint32_t size){
 const uint8_t *b=(const uint8_t *)data;uint32_t offset,required;
 if(!b||size<16||b[0]!='N'||b[1]!='E'||b[2]!='S'||b[3]!=0x1A)return -1;
 offset=16u+((b[6]&4u)?512u:0u);
 required=offset+(uint32_t)b[4]*16384u+(uint32_t)b[5]*8192u;
 if(!b[4]||required>size||required<offset)return -1;
 g_rom_data=b;g_rom_size=size;return 0;
}
uint32_t nes_osd_rom_size(void){return g_rom_size;}
void nes_osd_set_buttons(uint8_t buttons){g_buttons=buttons;}
char *osd_getromdata(void){return (char *)g_rom_data;}
void osd_getvideoinfo(vidinfo_t *info){info->default_width=NES_WIDTH;info->default_height=NES_HEIGHT;info->driver=&g_driver;}
void osd_getsoundinfo(sndinfo_t *info){info->sample_rate=22050;info->bps=16;}
int osd_init(void){return 0;}
void osd_shutdown(void){g_audio_callback=0;}
int osd_installtimer(int f,void *func,int fs,void *counter,int cs){(void)f;(void)func;(void)fs;(void)counter;(void)cs;return 0;}
void osd_setsound(void (*callback)(void *,int)){g_audio_callback=callback;}
void do_audio_frame(void){if(g_audio_callback)g_audio_callback(g_audio_scratch,22050/60);}
void osd_getinput(void){
 static const struct {uint8_t mask;int event;} map[]={
  {NES_OSD_A,event_joypad1_a},{NES_OSD_B,event_joypad1_b},
  {NES_OSD_SELECT,event_joypad1_select},{NES_OSD_START,event_joypad1_start},
  {NES_OSD_UP,event_joypad1_up},{NES_OSD_DOWN,event_joypad1_down},
  {NES_OSD_LEFT,event_joypad1_left},{NES_OSD_RIGHT,event_joypad1_right}};
 for(unsigned int i=0;i<sizeof(map)/sizeof(map[0]);i++){
  if((g_buttons^g_previous_buttons)&map[i].mask){event_t fn=event_get(map[i].event);
   if(fn)fn((g_buttons&map[i].mask)?INP_STATE_MAKE:INP_STATE_BREAK);}
 }
 g_previous_buttons=g_buttons;
}
void osd_getmouse(int *x,int *y,int *button){if(x)*x=0;if(y)*y=0;if(button)*button=0;}
void osd_fullname(char *dst,const char *src){
 unsigned int i=0;if(!dst)return;if(!src){dst[0]=0;return;}
 while(src[i]&&i<PATH_MAX){dst[i]=src[i];i++;}dst[i]=0;
}
char *osd_newextension(char *name,char *ext){(void)ext;return name;}
int osd_makesnapname(char *name,int length){(void)name;(void)length;return -1;}
void osd_togglefullscreen(int code){(void)code;}
void osd_set_video_scale(bool enabled){(void)enabled;}
int osd_main(int argc,char **argv){(void)argc;(void)argv;return 0;}
uint16_t *get_nes_palette(void){return g_palette_rgb565;}
uint8_t *osd_render_buffer(size_t length){return length<=sizeof(g_render_memory)?g_render_memory:0;}
bool forceConsoleReset=false;
