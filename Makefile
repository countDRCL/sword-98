CC      := gcc
CFLAGS  := -g -Wall -Wextra -O2 -std=c99 -Iinclude
LDFLAGS := 

TARGET  := pc98_emu
SRC_DIRS := src src/cpu src/pc98

SRCS := $(foreach dir, $(SRC_DIRS), $(wildcard $(dir)/*.c))
BUILD_DIR := build
OBJS      := $(patsubst %.c, $(BUILD_DIR)/%.o, $(SRCS))

all: $(TARGET)

$(TARGET): $(OBJS)
	@mkdir -p $(dir $@)
	$(CC) $(OBJS) -o $@ $(LDFLAGS)
	@echo "Build successful! Run with ./$(TARGET)"

$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD_DIR) $(TARGET)
	@echo "Cleaned build folder and target executable."

.PHONY: all clean
