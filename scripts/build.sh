#!/bin/bash

# بناء مشغل الإقلاع
nasm -f bin src/boot/boot.asm -o build/boot.bin

# إنشاء صورة قرص
dd if=/dev/zero of=build/testos.img bs=512 count=2880
dd if=build/boot.bin of=build/testos.img conv=notrunc

# جعل السكريبت قابل للتنفيذ
chmod +x scripts/build.sh
