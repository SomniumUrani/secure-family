CC = gcc
CFLAGS_RAYLIB = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11 -Iinclude -g

BIN_DIR = bin
OBJ_DIR = $(BIN_DIR)/obj

TARGET = $(BIN_DIR)/main

SOURCES = $(wildcard *.c)
OBJS = $(patsubst %.c, $(OBJ_DIR)/%.o, $(SOURCES))

all: $(TARGET)

$(TARGET): $(OBJS) | $(BIN_DIR)
	$(CC) -o $@ $^ $(CFLAGS_RAYLIB)

$(OBJ_DIR)/%.o: %.c | $(OBJ_DIR)
	$(CC) -c -o $@ $< $(CFLAGS_RAYLIB)

$(BIN_DIR):
	mkdir -p $(BIN_DIR)

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

clean:
	rm -rf $(BIN_DIR)

run: $(TARGET)
	./$(TARGET)
