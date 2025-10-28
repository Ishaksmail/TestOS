#!/bin/bash

# تشغيل في QEMU
qemu-system-i386 -fda build/testos.img

chmod +x scripts/run.sh
