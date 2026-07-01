# Compiler
CXX = g++

# Compiler flags
CXXFLAGS = -g -std=c++17 -O2 -w -Ilib

# Source files
SRC = $(wildcard src/*.cpp)
LIB = $(wildcard lib/*.cpp)

# Object files (put them in build/)
OBJ = $(SRC:src/%.cpp=build/src/%.o) \
      $(LIB:lib/%.cpp=build/lib/%.o)

# Executable name
TARGET = voyager

# Default target
all: $(TARGET)

# Link executable
$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^

# Compile src files
build/src/%.o: src/%.cpp
	mkdir -p build/src
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Compile lib files
build/lib/%.o: lib/%.cpp
	mkdir -p build/lib
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean build files
clean:
	rm -rf build $(TARGET)

.PHONY: all clean