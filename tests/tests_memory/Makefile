CXX      := g++
CXXFLAGS := -Wall -Wextra -O2 -MMD -MP -I../../src
LDFLAGS  :=
SRC_DIR  := ../../src
BUILD    := build
SRCS     := $(SRC_DIR)/memory.cpp
OBJS     := $(patsubst $(SRC_DIR)/%.cpp,$(BUILD)/%.o,$(SRCS))
TARGET   := memory_test 

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $@ $(LDFLAGS)

$(BUILD)/%.o: $(SRC_DIR)/%.cpp | $(BUILD)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD):
	mkdir -p $@

clean:
	rm -rf $(BUILD) $(TARGET)

-include $(OBJS:.o=.d)
.PHONY: clean
