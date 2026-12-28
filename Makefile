CC      := gcc
NASM    := nasm
CFLAGS  := -O0 -Wall

BUILD   := build
BIN     := bin

BINS := \
	$(BIN)/01-easy-strings \
	$(BIN)/02-easy-xor \
	$(BIN)/03-medium-strcmp \
	$(BIN)/04-hook-the-game

.PHONY: all clean docker-build docker-test

all: $(BINS)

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
$(BIN)/04-hook-the-game: challenges/04-hook-the-game/game.c | $(BIN)
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -rf $(BUILD) $(BIN)

docker-setup:
	docker compose up -d --build

docker-build: docker-setup
	docker compose exec crackme bash -c "make clean && make"

docker-test: docker-setup
	docker compose exec crackme bash -c '\
		./bin/01-easy-strings super_secret_123 && \
		./bin/02-easy-xor xor_secret && \
		./bin/03-medium-strcmp gdb_master_42'

test: all
	./bin/01-easy-strings super_secret_123 && \
	./bin/02-easy-xor xor_secret && \
	./bin/03-medium-strcmp gdb_master_42
