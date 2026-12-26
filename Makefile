CC      := gcc
AS      := gcc
LD      := gcc

CFLAGS  := -std=gnu11 -m32 -O2 -Wall -Wextra -Werror \
           -ffreestanding -fno-stack-protector -fno-pic -fno-pie \
           -fno-asynchronous-unwind-tables -mno-sse -mno-mmx -msoft-float
ASFLAGS := -m32 -ffreestanding
LDFLAGS := -m32 -nostdlib -no-pie -Wl,--build-id=none \
           -Wl,-T,linker.ld -Wl,-z,max-page-size=0x1000

BUILD := build

# Nofrendo is a ready-made NES emulator core, pinned as a Git submodule.
NOFRENDO_DIR := third_party/nofrendo/nofrendo
NOFRENDO_SOURCES := $(wildcard $(NOFRENDO_DIR)/*.c) \
                    $(wildcard $(NOFRENDO_DIR)/cpu/*.c) \
                    $(wildcard $(NOFRENDO_DIR)/libsnss/*.c) \
                    $(wildcard $(NOFRENDO_DIR)/nes/*.c) \
                    $(wildcard $(NOFRENDO_DIR)/sndhrdw/*.c) \
                    $(wildcard $(NOFRENDO_DIR)/mappers/*.c)
NOFRENDO_OBJECTS := $(patsubst $(NOFRENDO_DIR)/%.c,$(BUILD)/nofrendo/%.o,$(NOFRENDO_SOURCES))
NOFRENDO_INCLUDES := -I$(NOFRENDO_DIR) -I$(NOFRENDO_DIR)/cpu \
                     -I$(NOFRENDO_DIR)/libsnss -I$(NOFRENDO_DIR)/nes \
                     -I$(NOFRENDO_DIR)/sndhrdw
NOFRENDO_CFLAGS := -m32 -std=gnu17 -O2 -ffreestanding -fno-builtin \
                   -fno-stack-protector -fno-pic -fno-pie -mno-sse -mno-mmx \
                   -msoft-float $(NOFRENDO_INCLUDES) -w

.PHONY: all clean check check-nofrendo-core
all: $(BUILD)/emulator-os-nes-v0.1.iso

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/boot.o: src/boot.S | $(BUILD)
	$(AS) $(ASFLAGS) -c $< -o $@

$(BUILD)/kernel.o: src/kernel.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/kernel.elf: $(BUILD)/boot.o $(BUILD)/kernel.o linker.ld
	$(LD) $(LDFLAGS) -o $@ $(BUILD)/boot.o $(BUILD)/kernel.o -lgcc

check: $(BUILD)/kernel.elf
	grub-file --is-x86-multiboot $(BUILD)/kernel.elf

# Compile the upstream emulator core in isolation. It is intentionally not
# linked into the kernel until the Emulator-OS OSD/video/audio/input adapter
# and ROM/VFS path are implemented.
check-nofrendo-core: $(NOFRENDO_OBJECTS)
	@test -n "$(NOFRENDO_OBJECTS)"
	@echo "Nofrendo core compile check passed ($(words $(NOFRENDO_OBJECTS)) translation units)."

$(BUILD)/nofrendo/%.o: $(NOFRENDO_DIR)/%.c
	mkdir -p $(dir $@)
	$(CC) $(NOFRENDO_CFLAGS) -c $< -o $@

$(BUILD)/emulator-os-nes-v0.1.iso: $(BUILD)/kernel.elf boot/grub/grub.cfg
	mkdir -p $(BUILD)/iso/boot/grub
	cp $(BUILD)/kernel.elf $(BUILD)/iso/boot/kernel.elf
	cp boot/grub/grub.cfg $(BUILD)/iso/boot/grub/grub.cfg
	grub-mkrescue -o $@ $(BUILD)/iso

clean:
	rm -rf $(BUILD)
