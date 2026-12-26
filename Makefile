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

.PHONY: all clean check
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

$(BUILD)/emulator-os-nes-v0.1.iso: $(BUILD)/kernel.elf boot/grub/grub.cfg
	mkdir -p $(BUILD)/iso/boot/grub
	cp $(BUILD)/kernel.elf $(BUILD)/iso/boot/kernel.elf
	cp boot/grub/grub.cfg $(BUILD)/iso/boot/grub/grub.cfg
	grub-mkrescue -o $@ $(BUILD)/iso

clean:
	rm -rf $(BUILD)
