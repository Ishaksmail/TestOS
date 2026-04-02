.PHONY: build prepare-iso iso clean

CFLAGS = -m32 -ffreestanding -fno-stack-protector -nostdlib -fno-pic

build:
	nasm -f elf32 boot_headers/multiboot.asm -o build/multiboot.o
	nasm -f elf32 kernel/kernel_entry.asm -o build/kernel_entry.o

	gcc $(CFLAGS) -c kernel/kernel.c -o build/kernel.o
	gcc $(CFLAGS) -c kernel/screen.c -o build/screen.o
	gcc $(CFLAGS) -c kernel/utils.c -o build/utils.o
# 	gcc $(CFLAGS) -c kernel/io.h -o build/io.o

	ld -m elf_i386 -T linker.ld -o build/kernel.bin \
		build/multiboot.o build/kernel_entry.o \
		build/kernel.o build/screen.o build/utils.o

prepare-iso:
	mkdir -p iso/boot/grub
	cp build/kernel.bin iso/boot/kernel.bin
	cp grub/grub.cfg iso/boot/grub/grub.cfg

iso: build prepare-iso
	grub-mkrescue -o TestOS.iso iso

clean:
	rm -rf build/*.o build/kernel.bin TestOS.iso
