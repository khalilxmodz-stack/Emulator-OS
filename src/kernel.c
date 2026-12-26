#include <stdint.h>

#define VGA_COLUMNS 80
#define VGA_ROWS    25
#define VGA_MEMORY  ((volatile uint16_t *)0xB8000)

enum {
    COLOR_NORMAL = 0x0F,
    COLOR_HEADER = 0x1F,
    COLOR_ACCENT = 0x0B,
    COLOR_SUCCESS = 0x0A,
    COLOR_WARNING = 0x0E,
    COLOR_MUTED = 0x08
};

static void vga_put_cell(unsigned int x, unsigned int y, char ch, uint8_t color)
{
    if (x >= VGA_COLUMNS || y >= VGA_ROWS) {
        return;
    }

    VGA_MEMORY[y * VGA_COLUMNS + x] =
        ((uint16_t)color << 8) | (uint8_t)ch;
}

static void vga_clear(void)
{
    for (unsigned int y = 0; y < VGA_ROWS; ++y) {
        for (unsigned int x = 0; x < VGA_COLUMNS; ++x) {
            vga_put_cell(x, y, ' ', COLOR_NORMAL);
        }
    }
}

static void vga_fill_row(unsigned int y, uint8_t color)
{
    for (unsigned int x = 0; x < VGA_COLUMNS; ++x) {
        vga_put_cell(x, y, ' ', color);
    }
}

static void vga_write(unsigned int x, unsigned int y,
                      const char *text, uint8_t color)
{
    while (*text != '\0' && x < VGA_COLUMNS) {
        vga_put_cell(x, y, *text, color);
        ++x;
        ++text;
    }
}

void kernel_main(void)
{
    vga_clear();

    vga_fill_row(0, COLOR_HEADER);
    vga_fill_row(24, COLOR_HEADER);

    vga_write(2, 0, "EMULATOR-OS", COLOR_HEADER);
    vga_write(57, 0, "NES PROFILE  v0.1", COLOR_HEADER);

    vga_write(29, 5, "EMULATOR-OS", COLOR_ACCENT);
    vga_write(22, 8, "LEGACY X86 GAMING SYSTEM", COLOR_NORMAL);

    vga_write(5, 12, "[OK] Multiboot kernel started", COLOR_SUCCESS);
    vga_write(5, 14, "[OK] VGA text framebuffer available", COLOR_SUCCESS);
    vga_write(5, 16, "[..] USB storage driver: not implemented", COLOR_WARNING);
    vga_write(5, 17, "[..] FAT32 game library: not implemented", COLOR_WARNING);
    vga_write(5, 18, "[..] NES emulator: not implemented", COLOR_WARNING);

    vga_write(5, 21, "NEXT: USB HOST + MASS STORAGE + FAT32", COLOR_MUTED);
    vga_write(26, 24, "PENTIUM 4 / 32-BIT", COLOR_HEADER);

    for (;;) {
        __asm__ volatile ("hlt");
    }
}
