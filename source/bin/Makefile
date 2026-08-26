CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g -Iinclude
TARGET = chip8
SOURCES = opcodes.cpp 
OBJECTS = opcodes.o
ASM_FILES = opcodes.s

all: $(TARGET) $(ASM_FILES)

# Link object files to create the executable
$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJECTS) $(LIBS)

# Standard compilation: .cpp -> .o
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Assembly generation: .cpp -> .s
%.s: %.cpp
	$(CXX) -S $(CXXFLAGS) $< -o $@

clean:
	rm -f $(TARGET) $(OBJECTS) $(ASM_FILES)
