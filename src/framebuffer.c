#include "framebuffer.h"
typedef struct {
 volatile uint8_t *memory;
 uint32_t pitch,width,height;
 uint8_t bpp,bytes_per_pixel;
 uint8_t red_position,red_size,green_position,green_size,blue_position,blue_size;
 int ready;
} framebuffer_t;
static framebuffer_t g_fb;
static uint32_t channel_mask(uint8_t value,uint8_t size,uint8_t position) {
 if (!size || size>8 || position>=32) return 0;
 return ((((uint32_t)value*((1u<<size)-1u)+127u)/255u)<<position);
}
static uint32_t pack_rgb(uint32_t rgb) {
 return channel_mask((uint8_t)(rgb>>16),g_fb.red_size,g_fb.red_position) |
        channel_mask((uint8_t)(rgb>>8),g_fb.green_size,g_fb.green_position) |
        channel_mask((uint8_t)rgb,g_fb.blue_size,g_fb.blue_position);
}
int fb_init_from_multiboot(const multiboot_info_t *info) {
 uint64_t address;
 g_fb.ready=0;
 if (!info || !(info->flags&MULTIBOOT_INFO_FRAMEBUFFER) || info->framebuffer_type!=1) return 0;
 address=info->framebuffer_addr;
 if ((address>>32)!=0 || address==0) return 0;
 if (info->framebuffer_width<256 || info->framebuffer_height<224) return 0;
 if (info->framebuffer_bpp!=16 && info->framebuffer_bpp!=24 && info->framebuffer_bpp!=32) return 0;
 g_fb.bytes_per_pixel=(uint8_t)((info->framebuffer_bpp+7u)/8u);
 if (info->framebuffer_pitch<info->framebuffer_width*g_fb.bytes_per_pixel) return 0;
 g_fb.memory=(volatile uint8_t *)(uintptr_t)(uint32_t)address;
 g_fb.pitch=info->framebuffer_pitch; g_fb.width=info->framebuffer_width;
 g_fb.height=info->framebuffer_height; g_fb.bpp=info->framebuffer_bpp;
 g_fb.red_position=info->color.rgb.red_position; g_fb.red_size=info->color.rgb.red_mask_size;
 g_fb.green_position=info->color.rgb.green_position; g_fb.green_size=info->color.rgb.green_mask_size;
 g_fb.blue_position=info->color.rgb.blue_position; g_fb.blue_size=info->color.rgb.blue_mask_size;
 if (!g_fb.red_size || !g_fb.green_size || !g_fb.blue_size) return 0;
 if (g_fb.red_position+g_fb.red_size>info->framebuffer_bpp ||
     g_fb.green_position+g_fb.green_size>info->framebuffer_bpp ||
     g_fb.blue_position+g_fb.blue_size>info->framebuffer_bpp) return 0;
 g_fb.ready=1; return 1;
}
int fb_is_ready(void){return g_fb.ready;}
uint32_t fb_width(void){return g_fb.width;}
uint32_t fb_height(void){return g_fb.height;}
static void put_pixel(int x,int y,uint32_t rgb) {
 volatile uint8_t *d; uint32_t p;
 if (!g_fb.ready || x<0 || y<0 || (uint32_t)x>=g_fb.width || (uint32_t)y>=g_fb.height) return;
 d=g_fb.memory+(uint32_t)y*g_fb.pitch+(uint32_t)x*g_fb.bytes_per_pixel;
 p=pack_rgb(rgb); d[0]=(uint8_t)p; d[1]=(uint8_t)(p>>8);
 if(g_fb.bytes_per_pixel>=3)d[2]=(uint8_t)(p>>16);
 if(g_fb.bytes_per_pixel==4)d[3]=(uint8_t)(p>>24);
}
void fb_clear(uint32_t rgb) {
 if(!g_fb.ready)return;
 for(uint32_t y=0;y<g_fb.height;y++)for(uint32_t x=0;x<g_fb.width;x++)put_pixel((int)x,(int)y,rgb);
}
void fb_fill_rect(int x,int y,int w,int h,uint32_t rgb) {
 int x0=x,y0=y,x1=x+w,y1=y+h;
 if(!g_fb.ready||w<=0||h<=0)return;
 if (x0 < 0) x0 = 0;
 if (y0 < 0) y0 = 0;
 if(x1>(int)g_fb.width)x1=(int)g_fb.width;
 if(y1>(int)g_fb.height)y1=(int)g_fb.height;
 for(int py=y0;py<y1;py++)for(int px=x0;px<x1;px++)put_pixel(px,py,rgb);
}
void fb_draw_rect(int x,int y,int w,int h,uint32_t rgb) {
 if(w<=0||h<=0)return;
 fb_fill_rect(x,y,w,1,rgb);fb_fill_rect(x,y+h-1,w,1,rgb);
 fb_fill_rect(x,y,1,h,rgb);fb_fill_rect(x+w-1,y,1,h,rgb);
}
/* 5x7 glyphs; each byte is one column, bit zero is the top pixel. */
static const uint8_t font5x7[36][5]={
{0x7E,0x11,0x11,0x11,0x7E},{0x7F,0x49,0x49,0x49,0x36},{0x3E,0x41,0x41,0x41,0x22},
{0x7F,0x41,0x41,0x22,0x1C},{0x7F,0x49,0x49,0x49,0x41},{0x7F,0x09,0x09,0x09,0x01},
{0x3E,0x41,0x49,0x49,0x7A},{0x7F,0x08,0x08,0x08,0x7F},{0x00,0x41,0x7F,0x41,0x00},
{0x20,0x40,0x41,0x3F,0x01},{0x7F,0x08,0x14,0x22,0x41},{0x7F,0x40,0x40,0x40,0x40},
{0x7F,0x02,0x0C,0x02,0x7F},{0x7F,0x04,0x08,0x10,0x7F},{0x3E,0x41,0x41,0x41,0x3E},
{0x7F,0x09,0x09,0x09,0x06},{0x3E,0x41,0x51,0x21,0x5E},{0x7F,0x09,0x19,0x29,0x46},
{0x46,0x49,0x49,0x49,0x31},{0x01,0x01,0x7F,0x01,0x01},{0x3F,0x40,0x40,0x40,0x3F},
{0x1F,0x20,0x40,0x20,0x1F},{0x3F,0x40,0x38,0x40,0x3F},{0x63,0x14,0x08,0x14,0x63},
{0x07,0x08,0x70,0x08,0x07},{0x61,0x51,0x49,0x45,0x43},
{0x3E,0x51,0x49,0x45,0x3E},{0x00,0x42,0x7F,0x40,0x00},{0x62,0x51,0x49,0x49,0x46},
{0x22,0x41,0x49,0x49,0x36},{0x18,0x14,0x12,0x7F,0x10},{0x2F,0x49,0x49,0x49,0x31},
{0x3E,0x49,0x49,0x49,0x32},{0x01,0x71,0x09,0x05,0x03},{0x36,0x49,0x49,0x49,0x36},
{0x26,0x49,0x49,0x49,0x3E}};
static int glyph_index(char c){if(c>='A'&&c<='Z')return c-'A';if(c>='a'&&c<='z')return c-'a';if(c>='0'&&c<='9')return 26+c-'0';return -1;}
void fb_draw_text(int x,int y,const char *s,uint32_t rgb,unsigned int scale){
 if(!g_fb.ready||!s||!scale)return;
 while(*s){char c=*s++;int n=glyph_index(c);
  if (n >= 0) {
   for (int col = 0; col < 5; ++col) {
    for (int row = 0; row < 7; ++row) {
     if (font5x7[n][col] & (1u << row))
      fb_fill_rect(x + col * (int)scale, y + row * (int)scale,
                   (int)scale, (int)scale, rgb);
    }
   }
  } else if (c == '-') {
   fb_fill_rect(x, y + 3 * (int)scale, 5 * (int)scale, (int)scale, rgb);
  } else if (c == ':') {
   fb_fill_rect(x + 2 * (int)scale, y + (int)scale, (int)scale, (int)scale, rgb);
   fb_fill_rect(x + 2 * (int)scale, y + 5 * (int)scale, (int)scale, (int)scale, rgb);
  } else if (c == '.') {
   fb_fill_rect(x + 2 * (int)scale, y + 6 * (int)scale, (int)scale, (int)scale, rgb);
  }
  x+=6*(int)scale;
 }
}
void fb_blit_indexed(const uint8_t *pixels,uint32_t pitch,uint32_t sw,uint32_t sh,const uint32_t palette[256]){
 uint32_t dw,dh,left,top;
 if(!g_fb.ready||!pixels||!palette||!sw||!sh)return;
 if((uint64_t)g_fb.width*sh<=(uint64_t)g_fb.height*sw){dw=g_fb.width;dh=(uint32_t)((uint64_t)sh*dw/sw);}
 else{dh=g_fb.height;dw=(uint32_t)((uint64_t)sw*dh/sh);}
 if (!dw || !dh) return;
 left = (g_fb.width - dw) / 2;
 top = (g_fb.height - dh) / 2;
 for(uint32_t y=0;y<dh;y++){uint32_t sy=(uint32_t)((uint64_t)y*sh/dh);const uint8_t *row=pixels+sy*pitch;
  for(uint32_t x=0;x<dw;x++){uint32_t sx=(uint32_t)((uint64_t)x*sw/dw);put_pixel((int)(left+x),(int)(top+y),palette[row[sx]]);}
 }
}
