.PHONY: build prepare-iso iso clean

build:
	nasm -f elf32 boot_headers/multiboot.asm -o build/multiboot.o
	nasm -f elf32 kernel/kernel_entry.asm -o build/kernel_entry.o
	gcc -m32 -ffreestanding -c kernel/kernel.c -o build/kernel.o
	ld -m elf_i386 -T linker.ld -o build/kernel.bin build/multiboot.o build/kernel_entry.o build/kernel.o

prepare-iso:
	mkdir -p iso/boot/grub
	cp build/kernel.bin iso/boot/kernel.bin
	cp grub/grub.cfg iso/boot/grub/grub.cfg

iso: build prepare-iso
	grub-mkrescue -o TestOS.iso iso

clean:
	rm -rf build/*.o build/kernel.bin TestOS.iso
