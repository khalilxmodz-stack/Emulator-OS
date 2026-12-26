#ifndef EMULATOR_OS_NES_OSD_H
#define EMULATOR_OS_NES_OSD_H
#include <stdint.h>
enum { NES_OSD_A=1u<<0,NES_OSD_B=1u<<1,NES_OSD_SELECT=1u<<2,NES_OSD_START=1u<<3,
 NES_OSD_UP=1u<<4,NES_OSD_DOWN=1u<<5,NES_OSD_LEFT=1u<<6,NES_OSD_RIGHT=1u<<7 };
int nes_osd_set_rom(const void *rom_data,uint32_t rom_size);
uint32_t nes_osd_rom_size(void);
void nes_osd_set_buttons(uint8_t pressed_buttons);
#endif
