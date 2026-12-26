#include <stdint.h>
#include "multiboot.h"
#include "framebuffer.h"
#define VGA_COLUMNS 80
#define VGA_ROWS 25
#define VGA_MEMORY ((volatile uint16_t *)0xB8000)
enum { COLOR_NORMAL=0x0F, COLOR_HEADER=0x1F, COLOR_SUCCESS=0x0A, COLOR_WARNING=0x0E };
static void vga_put(unsigned int x,unsigned int y,char c,uint8_t color){
 if(x<VGA_COLUMNS&&y<VGA_ROWS)VGA_MEMORY[y*VGA_COLUMNS+x]=((uint16_t)color<<8)|(uint8_t)c;
}
static void vga_fallback(void){
 for(unsigned int y=0;y<VGA_ROWS;y++)for(unsigned int x=0;x<VGA_COLUMNS;x++)vga_put(x,y,' ',COLOR_NORMAL);
 const char *a="EMULATOR-OS  |  NES PROFILE";
 const char *b="[OK] MULTIBOOT KERNEL STARTED";
 const char *c="[!!] VBE FRAMEBUFFER UNAVAILABLE";
 const char *d="CHECK GRUB GFXMODE / BIOS VBE SUPPORT";
 for(unsigned int i=0;a[i];i++)vga_put(2+i,0,a[i],COLOR_HEADER);
 for(unsigned int i=0;b[i];i++)vga_put(5+i,5,b[i],COLOR_SUCCESS);
 for(unsigned int i=0;c[i];i++)vga_put(5+i,7,c[i],COLOR_WARNING);
 for(unsigned int i=0;d[i];i++)vga_put(5+i,9,d[i],COLOR_NORMAL);
}
static void graphics_splash(void){
 int w=(int)fb_width(),h=(int)fb_height();
 int pw=w>560?520:w-40,px=(w-pw)/2,py=(h-300)/2;
 fb_clear(0x080D18);fb_fill_rect(0,0,w,10,0x18A0A8);fb_fill_rect(0,h-10,w,10,0xE34B4B);
 fb_fill_rect(px,py,pw,300,0x111B2C);fb_draw_rect(px,py,pw,300,0x334B70);
 fb_fill_rect(px+24,py+24,8,8,0x18A0A8);fb_fill_rect(px+40,py+24,8,8,0xE34B4B);
 fb_fill_rect(px+56,py+24,8,8,0xE9B44C);
 fb_draw_text(px+32,py+62,"EMULATOR-OS",0xF3F6FC,3);
 fb_draw_text(px+32,py+112,"NES GAMING PROFILE",0x55D6D0,2);
 fb_fill_rect(px+32,py+154,pw-64,2,0x334B70);
 fb_fill_rect(px+32,py+180,10,10,0x39C46A);fb_draw_text(px+52,py+180,"FRAMEBUFFER ONLINE",0xDCE6F3,1);
 fb_fill_rect(px+32,py+210,10,10,0xE9B44C);fb_draw_text(px+52,py+210,"WAITING FOR USB GAME LIBRARY",0xDCE6F3,1);
 fb_draw_text(px+32,py+262,"PENTIUM 4 - 32 BIT",0x8FA3BF,1);
}
void kernel_main(uint32_t magic,const multiboot_info_t *info){
 if(magic!=MULTIBOOT_BOOTLOADER_MAGIC||!fb_init_from_multiboot(info))vga_fallback();
 else graphics_splash();
 for(;;)__asm__ volatile("hlt");
}
