# Simple makefile for C++ (Lab 9)
CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -O2
TARGET   := lab9
SRC      := Lab9.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $@ $(SRC)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)
