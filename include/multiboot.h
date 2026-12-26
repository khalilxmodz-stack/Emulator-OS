#ifndef EMULATOR_OS_MULTIBOOT_H
#define EMULATOR_OS_MULTIBOOT_H
#include <stdint.h>
typedef struct __attribute__((packed)) multiboot_info {
 uint32_t flags, mem_lower, mem_upper, boot_device, cmdline, mods_count, mods_addr;
 uint8_t symbols[16];
 uint32_t mmap_length, mmap_addr, drives_length, drives_addr, config_table, boot_loader_name, apm_table;
 uint32_t vbe_control_info, vbe_mode_info;
 uint16_t vbe_mode, vbe_interface_seg, vbe_interface_off, vbe_interface_len;
 uint64_t framebuffer_addr;
 uint32_t framebuffer_pitch, framebuffer_width, framebuffer_height;
 uint8_t framebuffer_bpp, framebuffer_type;
 union {
  struct { uint32_t palette_addr; uint16_t palette_num_colors; } indexed;
  struct { uint8_t red_position, red_mask_size, green_position, green_mask_size, blue_position, blue_mask_size; } rgb;
 } color;
} multiboot_info_t;
#define MULTIBOOT_BOOTLOADER_MAGIC 0x2BADB002u
#define MULTIBOOT_INFO_FRAMEBUFFER (1u << 12)
#endif
