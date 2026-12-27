# Host-side unit tests for the irrigation decision logic.
#
#   make -C tests test     build and run the tests
#   make -C tests clean    remove build output

CXX ?= g++
CXXFLAGS ?= -std=c++11 -Wall -Wextra -Werror -O2
FIRMWARE_DIR := ../firmware/Smart_Irrigation
BUILD_DIR := build
TARGET := $(BUILD_DIR)/test_irrigation_logic

.PHONY: all test clean

all: $(TARGET)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(TARGET): test_irrigation_logic.cpp $(FIRMWARE_DIR)/irrigation_logic.cpp $(FIRMWARE_DIR)/irrigation_logic.h | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -I$(FIRMWARE_DIR) test_irrigation_logic.cpp $(FIRMWARE_DIR)/irrigation_logic.cpp -o $(TARGET)

test: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(BUILD_DIR)
