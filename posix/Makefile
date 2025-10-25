CC ?= gcc
CFLAGS ?= -O2
INCLUDES := -Isrc
SRCS := ../src/main.c ../src/patcher.c ../src/crc32.c ../src/gf2.c ../src/io.c
OBJS := obj/main.o obj/patcher.o obj/crc32.o obj/gf2.o obj/io.o
BIN := bin/AntiCRC_CrcPatcher_C

all: $(BIN)

obj:
	mkdir -p obj
bin:
	mkdir -p bin

obj/main.o: ../src/main.c ../src/patcher.h ../src/compat.h | obj
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@
obj/patcher.o: ../src/patcher.c ../src/patcher.h ../src/crc32.h ../src/gf2.h ../src/io.h ../src/compat.h | obj
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@
obj/crc32.o: ../src/crc32.c ../src/crc32.h ../src/compat.h | obj
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@
obj/gf2.o: ../src/gf2.c ../src/gf2.h ../src/compat.h | obj
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@
obj/io.o: ../src/io.c ../src/io.h | obj
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

ifeq ($(OS),Windows_NT)
WINLIBS := -luser32
endif

$(BIN): $(OBJS) | bin
	$(CC) $(CFLAGS) $(OBJS) $(WINLIBS) -o $(BIN)

clean:
	- rm -rf obj bin
