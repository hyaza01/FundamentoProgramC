CC = gcc
CFLAGS = -Wall -Wextra -pedantic -std=c99 -Iinclude
SRC = $(wildcard src/*.c)
OBJ = $(patsubst src/%.c, build/%.o, $(SRC))
TARGET = rpg

ifeq ($(OS),Windows_NT)
    EXE = $(TARGET).exe
    RUN_CMD = $(EXE)
    MKDIR = powershell -Command "if (!(Test-Path build)) { New-Item -ItemType Directory -Path build | Out-Null }"
else
    EXE = $(TARGET)
    RUN_CMD = ./$(EXE)
    MKDIR = mkdir -p build
endif

all: $(EXE)

$(EXE): $(OBJ)
	$(CC) $(CFLAGS) $^ -o $@

build/%.o: src/%.c | build
	$(CC) $(CFLAGS) -c $< -o $@

build:
	$(MKDIR)

run: all
	$(RUN_CMD)

clean:
	$(RM) -f $(OBJ) $(EXE)
