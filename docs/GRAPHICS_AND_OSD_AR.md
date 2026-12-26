# Graphics Framebuffer وطبقة Nofrendo

## المنفذ في هذه المرحلة
- طلب Multiboot 1 وضع linear RGB بدقة 640x480x32.
- تمرير boot magic ومؤشر Multiboot إلى kernel.
- التحقق من framebuffer flag، نوع direct RGB، العنوان 32-bit، pitch، الدقة، وRGB masks.
- دعم 16/24/32 bpp مع VGA text fallback.
- شاشة إقلاع رسومية و5x7 font.
- طبقة Nofrendo OSD: viddriver، palette، indexed-frame presentation، input event mapping، ROM pointer، ومخزن PPU.
- فحص iNES magic وحجم header/trainer/PRG/CHR قبل قبول ROM.

## ما زال مطلوباً قبل تشغيل لعبة
- ربط OSD بمحرك Nofrendo داخل kernel وإضافة heap/runtime اللازمة للمحاكي.
- PS/2 keyboard driver لتغذية `nes_osd_set_buttons()`.
- USB host controller + USB Mass Storage + FAT32 لقراءة ROM من الفلاش.
- ربط الصوت ببطاقة PC audio؛ حالياً يوجد silent sink فقط.
- اختبار وضع VBE على اللوحة الأم الفعلية؛ بعض أجهزة Pentium 4 لا تدعم 640x480x32.

## مسار التشغيل النهائي
BIOS USB boot -> GRUB/Multiboot -> Emulator-OS -> framebuffer + heap + input
-> USB storage/FAT32 -> validate .nes -> Nofrendo cartridge -> frame/audio/input.

لا تتضمن الشيفرة ROM تجارية؛ استخدم ملفات تملكها أو مرخصة لك.
