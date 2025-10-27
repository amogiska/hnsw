# Compiler settings
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Werror -I./include
LDFLAGS = -lstdc++

# Directories
SRC_DIR = src
BUILD_DIR = build
INCLUDE_DIR = include

# Target executable
TARGET = $(BUILD_DIR)/nsw

# Source files
SOURCES = $(wildcard $(SRC_DIR)/*.cpp)
OBJECTS = $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(SOURCES))

# Default target
.PHONY: build run clean

build: $(TARGET)

$(TARGET): $(OBJECTS)
	@mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(LDFLAGS) -o $(TARGET) $(OBJECTS)
	@echo "Build complete: $(TARGET)"

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c -o $@ $<

run: build
	@echo "Running $(TARGET) with $(VECTORS) vectors..."
	@./$(TARGET) $(VECTORS)

# Default number of vectors if not specified
VECTORS ?= 1000

clean:
	rm -rf $(BUILD_DIR)
	@echo "Clean complete"
