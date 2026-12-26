[![Build Emulator-OS NES ISO](https://github.com/khalilxmodz-stack/Emulator-OS/actions/workflows/build.yml/badge.svg)](https://github.com/khalilxmodz-stack/Emulator-OS/actions/workflows/build.yml)

# Emulator-OS

**Emulator-OS** is a lightweight, modular operating-system project intended to host dedicated gaming and emulation environments. The first development target is an NES-focused gaming system for legacy x86 PCs.

## Current target: NES on Pentium 4

| Component | Initial target |
|---|---|
| CPU | Intel Pentium 4, x86 32-bit |
| RAM | 2 GB |
| Display | VGA text mode (initial bring-up) |
| Firmware | Legacy BIOS |
| Boot device | 16 GB USB flash drive |
| Bootloader | GRUB / Multiboot |
| Kernel | Custom freestanding C + x86 Assembly |

## Current status

**NES bring-up v0.1** provides a bootable Multiboot kernel and a basic VGA status screen. It is the first foundation, not yet a complete gaming OS.

Not implemented yet: USB host-controller support, USB mass-storage, FAT32, gamepad input, audio drivers, NES emulation, save states, and the graphical game library.

## Build

GitHub Actions builds the bootable ISO on every push to `main` and can also be started manually from the Actions tab.

The workflow installs the required 32-bit GCC and GRUB tools, validates the Multiboot kernel, builds the ISO, and publishes it as an artifact named **Emulator-OS-NES-ISO**.

For a local Debian/Ubuntu build, install:

```sh
sudo apt-get update
sudo apt-get install -y build-essential gcc-multilib grub-pc-bin grub-common xorriso mtools make
make clean all check
```

Output: `build/emulator-os-nes-v0.1.iso`

## Booting on the Pentium 4

1. Download the ISO artifact from a successful GitHub Actions run.
2. Write the ISO image to a USB flash drive using Rufus or another ISO-writing tool.
3. In BIOS, enable USB Legacy Support if available and put USB-HDD first in the boot order.
4. Boot the machine from the USB drive.

Some Pentium 4 motherboards cannot boot from USB, or support only particular USB-HDD/USB-ZIP modes. Actual support depends on the motherboard BIOS; the ISO itself cannot add missing firmware USB-boot support.

## Project direction

Emulator-OS is intended to support more than NES in the future. The architecture will be modular, with NES as the first platform profile. See [docs/ROADMAP_AR.md](docs/ROADMAP_AR.md).

## License

No license has been selected yet. Until one is added, normal copyright restrictions apply.
