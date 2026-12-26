#ifndef EMULATOR_OS_FRAMEBUFFER_H
#define EMULATOR_OS_FRAMEBUFFER_H
#include <stdint.h>
#include <stddef.h>
#include "multiboot.h"
int fb_init_from_multiboot(const multiboot_info_t *info);
int fb_is_ready(void);
uint32_t fb_width(void);
uint32_t fb_height(void);
void fb_clear(uint32_t rgb);
void fb_fill_rect(int x,int y,int width,int height,uint32_t rgb);
void fb_draw_rect(int x,int y,int width,int height,uint32_t rgb);
void fb_draw_text(int x,int y,const char *text,uint32_t rgb,unsigned int scale);
void fb_blit_indexed(const uint8_t *pixels,uint32_t source_pitch,uint32_t source_width,
                     uint32_t source_height,const uint32_t palette_rgb[256]);
#endif
