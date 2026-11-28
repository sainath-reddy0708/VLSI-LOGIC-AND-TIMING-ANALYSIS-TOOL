
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude

SRC = src/main.cpp src/algorithm.cpp src/utilities.cpp

TARGET = vlsi_analyzer
TEST_TARGET = test_runner

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

test: tests/test.cpp src/algorithm.cpp src/utilities.cpp
	$(CXX) $(CXXFLAGS) tests/test.cpp src/algorithm.cpp src/utilities.cpp -o $(TEST_TARGET)
	./$(TEST_TARGET)

clean:
	rm -f $(TARGET) $(TEST_TARGET)

.PHONY: all test clean
