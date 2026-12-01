CMAKE ?= cmake
BUILD_DIR ?= build
N ?= 100

.PHONY: all configure run clean

all: configure
	$(CMAKE) --build $(BUILD_DIR)

configure:
	$(CMAKE) -S . -B $(BUILD_DIR)

run: all
	./$(BUILD_DIR)/triangles_exec $(N)

clean:
	$(CMAKE) -E rm -rf $(BUILD_DIR)
