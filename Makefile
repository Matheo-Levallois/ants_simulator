CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Werror -Iinclude

SRC_DIR   := src
BUILD_DIR := build
TEST_DIR  := test

TARGET      := ant_colony
TEST_TARGET := test_cells

# Tous les .cpp de src/ et de ses sous-dossiers, sauf main.cpp.
LIB_SRCS := $(filter-out $(SRC_DIR)/main.cpp, \
	$(wildcard $(SRC_DIR)/*.cpp $(SRC_DIR)/*/*.cpp))
LIB_OBJS := $(patsubst $(SRC_DIR)/%.cpp, $(BUILD_DIR)/%.o, $(LIB_SRCS))

MAIN_OBJ := $(BUILD_DIR)/main.o
TEST_OBJ := $(BUILD_DIR)/test_cells.o

.PHONY: all test run clean

all: $(TARGET)

$(TARGET): $(LIB_OBJS) $(MAIN_OBJ)
	$(CXX) $(CXXFLAGS) $^ -o $@

test: $(TEST_TARGET)
	./$(TEST_TARGET)

$(TEST_TARGET): $(LIB_OBJS) $(TEST_OBJ)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR)/test_cells.o: $(TEST_DIR)/test_cells.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

clean:
	rm -rf $(BUILD_DIR) $(TARGET) $(TEST_TARGET)