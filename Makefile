CC = gcc
CFLAGS = -Wall -g -Iinclude

SRC_DIR = src
INC_DIR = include
BUILD_DIR = build

TARGET = dict2
SRCS = $(SRC_DIR)/main.c $(SRC_DIR)/record.c $(SRC_DIR)/linklist.c \
       $(SRC_DIR)/bit.c $(SRC_DIR)/search_output.c $(SRC_DIR)/ptree.c
OBJS = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SRCS))

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

clean:
	rm -rf $(BUILD_DIR) $(TARGET)
