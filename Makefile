CC ?= cc
CFLAGS = -std=c99 -Wall -Wextra -Os
HDR = src/errors.h src/program.h src/vm.h
SRC = src/main.c src/program.c src/vm.c src/errors.c
OBJ = $(SRC:.c=.o)

ifeq ($(OS),Windows_NT)
TARGET = btwa.exe
TEST_CMD = powershell -NoProfile -ExecutionPolicy Bypass -File tests/run_tests.ps1
else
TARGET = btwa
TEST_CMD = ./tests/run_tests.sh
endif

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $(OBJ)
	strip $(TARGET)

$(OBJ): $(HDR)

src/%.o: src/%.c
	$(CC) $(CFLAGS) -c -o $@ $<

test: $(TARGET)
	$(TEST_CMD)

clean:
	rm -f btwa btwa.exe $(OBJ)

.PHONY: all test clean
