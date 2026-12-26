# NES emulator core integration

Emulator-OS uses **Nofrendo** as its first NES emulation core. We are reusing an existing emulator implementation rather than writing a new 6502 CPU, PPU, APU, and cartridge mapper engine.

## Selected upstream

- Project: https://github.com/esp-cpp/nofrendo
- Pinned upstream commit: `e53ca302832a801bd4a84e47aa88f9db05944bd3`
- Source core: `third_party/nofrendo/nofrendo/`
- License stated by this upstream port: GNU Library General Public License v2 (LGPL-2.0). Keep the submodule and its original copyright/license notices intact.

The esp-cpp project keeps the Nofrendo engine separate from its board/firmware glue and exposes a lifecycle similar to init, run one frame, save/load, and deinit. That separation is useful as a porting reference, but its ESP32-specific glue is **not** used directly by Emulator-OS.

## What this commit does

- Pins the upstream Nofrendo repository as a Git submodule.
- Makes GitHub Actions fetch the submodule.
- Adds a compile-only check for the upstream C engine on the 32-bit x86 toolchain.

The emulator is **not yet linked into or executed by the kernel**. The compile-only check proves its source files can be compiled by our toolchain; it does not prove ROM loading, graphics, sound, or controls are working.

## Required Emulator-OS adapter

The next integration layer must replace Nofrendo's host-specific OSD services with Emulator-OS services:

1. ROM bytes supplied from the future FAT32/USB storage layer.
2. Nofrendo video driver connected to a linear framebuffer.
3. Input events mapped from PS/2 keyboard first, then USB gamepads.
4. Audio callback connected to a PC audio device driver (or a silent backend during first bring-up).
5. Memory allocation connected to the kernel heap.

## Graphics dependency

The current kernel only writes VGA text memory at `0xB8000`. NES output is 256x240 pixels, so we must negotiate a graphics framebuffer through the boot protocol (or set a VBE mode before entering protected mode) before the emulator can display a game.

## Future runtime flow

```text
BIOS USB boot
  -> GRUB
  -> Emulator-OS kernel
  -> initialize framebuffer / memory / input
  -> USB mass storage + FAT32
  -> read selected .nes ROM into memory
  -> Nofrendo: load cartridge
  -> Nofrendo: emulate frame
  -> Emulator-OS: present pixels / play audio / poll controls
```

Only user-provided or properly licensed ROM images should be used; no game ROMs are included in this repository.
