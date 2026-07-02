CXX = g++
CXXFLAGS = -std=c++17 -Wall -g
LIBS = -lSDL3
TARGET = chip8
SOURCES = main.cpp
OBJECTS = main.o
ASM_FILES = main.s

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
