# btwa interpreter: Linux, macOS, and MSYS2/MinGW (GNU make).
CC      ?= cc
CFLAGS  ?= -std=c99 -Wall -Wextra -Os
STRIP   ?= strip

ifeq ($(OS),Windows_NT)
EXE := .exe
TEST := powershell -NoProfile -ExecutionPolicy Bypass -File tests/run_tests.ps1
else
EXE :=
TEST := sh tests/run_tests.sh
endif

TARGET := btwa$(EXE)
SRC    := $(wildcard src/*.c)
OBJ    := $(SRC:.c=.o)

.PHONY: all test clean

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $(OBJ)
	-$(STRIP) $@

src/%.o: src/%.c $(wildcard src/*.h)
	$(CC) $(CFLAGS) -c -o $@ $<

test: $(TARGET)
	$(TEST)

clean:
	rm -f btwa btwa.exe $(OBJ)
