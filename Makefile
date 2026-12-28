CC      := clang
NASM    := nasm
CFLAGS  := -O0 -Wall

UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Darwin)
    ASM_FMT := macho64
    SDK     := $(shell xcrun --show-sdk-path)
    ASM_LD  := $(CC) -arch x86_64 -nostdlib \
               -Wl,-e,_start \
               -Wl,-syslibroot,$(SDK) \
               -Wl,-lSystem
else
    ASM_FMT := elf64
    ASM_LD  := ld
endif

BUILD   := build
BIN     := bin

# Binaires finaux
BINS := \
	$(BIN)/01-easy-strings \
	$(BIN)/02-easy-xor \
	$(BIN)/03-medium-strcmp \
	$(BIN)/04-hard-asm-check

.PHONY: all clean

all: $(BINS)

# Création des dossiers
$(BUILD) $(BIN):
	mkdir -p $@

# --- 01 ---
$(BIN)/01-easy-strings: challenges/01-easy-strings/chall.c | $(BIN)
	$(CC) $(CFLAGS) -o $@ $<

# --- 02 ---
$(BIN)/02-easy-xor: challenges/02-easy-xor/chall.c | $(BIN)
	$(CC) $(CFLAGS) -o $@ $<

# --- 03 ---
$(BIN)/03-medium-strcmp: challenges/03-medium-strcmp/chall.c | $(BIN)
	$(CC) $(CFLAGS) -o $@ $<

# --- 04 ---
$(BIN)/04-hard-asm-check: $(BUILD)/04-hard-asm-check.o | $(BIN)
	$(ASM_LD) $< -o $@

$(BUILD)/04-hard-asm-check.o: challenges/04-hard-asm-check/chall_macos.asm | $(BUILD)
	$(NASM) -f $(ASM_FMT) $< -o $@

clean:
	rm -rf $(BUILD) $(BIN)
