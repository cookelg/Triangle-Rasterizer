# Compiler and flags
CXX			:= g++
CXXFLAGS	:= -std=c++20 -Wall -Wextra -g 
CPPFLAGS	:= -Iinclude -MMD -MP
# Executable name 
TARGET		:= TriangleRasterizer

# Automaticall find all .cpp files and generate corresponding .o object file names 
SRCS		:= $(wildcard src/*.cpp)
OBJS		:= $(patsubst src/%.cpp,build/%.o,$(SRCS))
DEPS		:= $(OBJS:.o=.d)

# Default rule: build the Executable
all: $(TARGET)

# Link object files into the final binary
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

# Compile each .cpp file into a .o file
build/%.o: src/%.cpp
	mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@

# Remove compiled artifacts
clean:
	rm -rf $(OBJS) $(TARGET) $(DEPS)

.PHONY: all clean

-include $(DEPS)

$(info SRCS = $(SRCS))
$(info OBJS = $(OBJS))

