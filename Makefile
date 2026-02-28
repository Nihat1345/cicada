CXX := g++
CXXFLAGS := -Wall -Wextra -Werror -std=c++20 -g -O0 -Iinclude

TARGET := cicada
TEST_TARGET := target

SRC_DIR := src
INC_DIR := include
TEST_DIR := test

SRC := $(wildcard $(SRC_DIR)/*.cpp)
OBJ := $(SRC:.cpp=.o)

MAIN := cicada.cpp
MAIN_OBJ := $(MAIN:.cpp=.o)

TEST_SRC := $(TEST_DIR)/target.cpp
TEST_OBJ := $(TEST_SRC:.cpp=.o)

.PHONY: all clean test

all: $(TARGET)

$(TARGET): $(MAIN_OBJ) $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(MAIN_OBJ): $(MAIN)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(SRC_DIR)/%.o: $(SRC_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

test: $(TEST_TARGET)

$(TEST_TARGET): $(TEST_OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(TEST_OBJ): $(TEST_SRC)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(SRC_DIR)/*.o
	rm -f *.o
	rm -f $(TEST_DIR)/*.o
	rm -f $(TARGET)
	rm -f $(TEST_TARGET)
