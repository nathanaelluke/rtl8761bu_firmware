CC      := clang
LD      := ld.lld
OBJCOPY := llvm-objcopy
OBJDUMP := llvm-objdump
PYTHON  := python3

RTL_DEBUG_LOG ?= 0
FW_VERSION    ?= 0xDFC6D92D

CFLAGS := --target=mipsel-linux-gnu -march=mips1 -Oz -flto \
          -mno-abicalls -fno-pic -G 0 -ffreestanding -fno-builtin -fno-stack-protector \
          -mno-check-zero-division -ffunction-sections -fdata-sections \
          -DRTL_DEBUG_LOG=$(RTL_DEBUG_LOG) \
          -Iinclude -std=gnu11 -Wall -Wextra \
          -Wno-deprecated-non-prototype -Wno-bitwise-op-parentheses \
          -Wno-shift-op-parentheses -Wno-parentheses -Wno-unused-but-set-variable \
          -Wno-unused-parameter -Wno-sign-compare -Wno-int-conversion \
          -Wno-pointer-sign -Wno-incompatible-pointer-types \
          -Wno-int-to-pointer-cast -Wno-pointer-to-int-cast \
          -Wno-cast-function-type-mismatch -Wno-compare-distinct-pointer-types \
          -Wno-address-of-packed-member

ASFLAGS := --target=mipsel-linux-gnu -march=mips1 -mno-abicalls -fno-pic \
           -DRTL_DEBUG_LOG=$(RTL_DEBUG_LOG)

LDFLAGS := -T linker.ld -L . --gc-sections -nostdlib \
           -mllvm -mcpu=mips1 -mllvm -mattr=+noabicalls -mllvm --mno-check-zero-division

BUILD := build

C_SRCS := src/hold_scores.c \
          src/le_packets.c src/le_priority.c \
          src/page_scan.c \
          src/patch_init.c \
          src/patch_data.c \
          src/patch_core.c \
          src/patch_hci.c \
          src/patch_radio.c

S_SRCS := src/entry.S \
          src/rom_thunks.S

OBJS := $(patsubst src/%.c,$(BUILD)/%.o,$(C_SRCS)) \
        $(patsubst src/%.S,$(BUILD)/%.o,$(S_SRCS))

.PHONY: all check clean

all: $(BUILD)/rtl8761bu_fw.bin check

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/%.o: src/%.c include/rtl8761bu.h include/rom_api.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/%.o: src/%.S | $(BUILD)
	$(CC) $(ASFLAGS) -c $< -o $@

$(BUILD)/firmware.elf: $(OBJS) linker.ld rom_symbols.ld
	$(LD) $(LDFLAGS) $(OBJS) -o $@

$(BUILD)/patch.bin: $(BUILD)/firmware.elf
	$(OBJCOPY) -O binary --remove-section=.got $< $@

$(BUILD)/rtl8761bu_fw.bin: $(BUILD)/patch.bin tools/pack_fw.py
	$(PYTHON) tools/pack_fw.py --version $(FW_VERSION) $< $@

check: $(BUILD)/firmware.elf
	! $(OBJDUMP) -d -j .text $< | grep -E '[[:space:]](lwl|lwr|swl|swr)[[:space:]]'
	! $(OBJDUMP) -d -j .text $< | grep -E '[[:space:]]jal[[:space:]]+0x[0-9a-f]+[[:space:]]+<[^>]*[-+]0x[13579bdf]>'

clean:
	rm -rf $(BUILD)
