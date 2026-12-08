CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic -O2

SRC_DIR := src
BUILD_DIR := build
TARGET := advcalc
SOURCES := $(wildcard $(SRC_DIR)/*.c)
OBJECTS := $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SOURCES))

.RECIPEPREFIX = >
.PHONY: all clean test

all: $(TARGET)

$(TARGET): $(OBJECTS)
> $(CC) $(CFLAGS) -o $@ $(OBJECTS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
> $(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR):
> mkdir -p $(BUILD_DIR)

test: $(TARGET)
> ./$(TARGET) < tests/session.in > $(BUILD_DIR)/session.out
> diff -u tests/session.expected $(BUILD_DIR)/session.out

clean:
> rm -rf $(BUILD_DIR) $(TARGET)
