CXX ?= clang++
SDL2_CONFIG ?= /opt/homebrew/bin/sdl2-config

BUILD_DIR := build
TARGET := $(BUILD_DIR)/vibekit
SOURCES := $(wildcard src/*.cpp)

CXXFLAGS := -std=c++20 -Wall -Wextra -Wpedantic -Werror -Ithird_party/stb $(shell $(SDL2_CONFIG) --cflags)
LDFLAGS := $(shell $(SDL2_CONFIG) --libs)

.PHONY: all clean smoke

all: $(TARGET)

$(TARGET): $(SOURCES)
	@mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)

smoke: $(TARGET)
	./scripts/smoke_test.sh

clean:
	rm -rf $(BUILD_DIR)

