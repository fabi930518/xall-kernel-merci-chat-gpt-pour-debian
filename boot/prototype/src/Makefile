CC ?= gcc
CROSS_COMPILE ?= x86_64-w64-mingw32-
EFI_DIR ?= /usr
BUILD ?= build
EFI_INC := $(EFI_DIR)/include/efi
CFLAGS_COMMON := -std=c11 -O2 -Wall -Wextra -Werror
EFI_FLAGS := -ffreestanding -fno-stack-protector -fno-builtin -mno-red-zone -DGNU_EFI_USE_MS_ABI -I$(EFI_INC) -I$(EFI_INC)/x86_64 -I$(BUILD)

all: $(BUILD)/bootxall.efi

$(BUILD):
	mkdir -p "$@"

$(BUILD)/kernel.xall $(BUILD)/kernel.inc &: kernel.xas assemble.py | $(BUILD)
	python3 assemble.py kernel.xas $(BUILD)/kernel.xall $(BUILD)/kernel.inc

$(BUILD)/test: test.c vm.c vm.h $(BUILD)/kernel.inc
	$(CC) $(CFLAGS_COMMON) -I$(BUILD) test.c vm.c -o "$@"

test: $(BUILD)/test
	$(BUILD)/test

$(BUILD)/efi.obj: efi.c vm.h $(BUILD)/kernel.inc
	$(CROSS_COMPILE)gcc $(CFLAGS_COMMON) $(EFI_FLAGS) -c "$<" -o "$@"

$(BUILD)/vm-efi.obj: vm.c vm.h | $(BUILD)
	$(CROSS_COMPILE)gcc $(CFLAGS_COMMON) $(EFI_FLAGS) -c "$<" -o "$@"

$(BUILD)/bootxall.efi: $(BUILD)/efi.obj $(BUILD)/vm-efi.obj
	$(CROSS_COMPILE)ld --subsystem 10 --entry efi_main --enable-reloc-section --dynamicbase --nxcompat --strip-all --no-insert-timestamp $^ -o "$@"

.PHONY: all test
