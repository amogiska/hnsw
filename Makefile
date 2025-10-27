# Compiler settings
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Werror -I.
LDFLAGS = -lstdc++

# Directories
SRC_DIR = src
BUILD_DIR = build
INCLUDE_DIR = include

# Target executable
TARGET = $(BUILD_DIR)/nsw

# Source files
SOURCES = $(SRC_DIR)/main.cpp $(SRC_DIR)/nsw.cpp $(SRC_DIR)/hnsw_core.cpp
OBJECTS = $(SOURCES:$(SRC_DIR)/%.cpp=$(BUILD_DIR)/%.o)

# Default target
.PHONY: build run clean

build: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(LDFLAGS) -o $(TARGET) $(OBJECTS)
	@echo "Build complete: $(TARGET)"

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c -o $@ $<

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

run: build
	@echo "Running $(TARGET)..."
	@./$(TARGET)

clean:
	rm -rf $(BUILD_DIR)
	@echo "Clean complete"
