# Makefile for compiling the project with g++

# Compiler
CXX = g++

# Compiler flags
CXXFLAGS = -Iinclude

# Output executable name
TARGET = main

# Source files
SRC = src/memoryManager.cpp \
      src/mapTask.cpp \
      src/singleLevelTask.cpp \
      src/twoLevelTask.cpp \
      src/performanceModule.cpp \
      src/inputOutputManager.cpp \
      src/memoryUtil.cpp \
      src/main.cpp

# Object files (replace .cpp with .o for each source file)
OBJ = $(SRC:.cpp=.o)

# Default target
all: $(TARGET)

# Linking the executable
$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJ)

# Compiling .cpp → .o
src/%.o: src/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

# Clean up
clean:
	rm -f $(OBJ) $(TARGET) traceGenerator

# Build the test trace generator
traceGenerator: src/traceGenerator.cpp
	$(CXX) $(CXXFLAGS) -pthread src/traceGenerator.cpp -o traceGenerator


# Run the test generator
runTraceGen: traceGenerator
	./traceGenerator

# Phony targets
.PHONY: all clean traceGenerator runTraceGen