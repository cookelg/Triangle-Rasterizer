# Compiler and flags
CC			:= gcc
SANITIZE	:= -fsanitize=address,undefined
CFLAGS		:= -std=c17 -Wall -Wextra -g -Wpedantic $(SANITIZE)
CPPFLAGS	:= -Iinclude -MMD -MP $(shell pkg-config --cflags sdl2)
LDFLAGS		:= $(SANITIZE)
LDLIBS		:= $(shell pkg-config --libs sdl2) -lm
# Executable name 
TARGET		:= TriangleRasterizer

# Automaticall find all .cpp files and generate corresponding .o object file names 
SRCS		:= $(wildcard src/*.c)
OBJS		:= $(patsubst src/%.c,build/%.o,$(SRCS))
DEPS		:= $(OBJS:.o=.d)

# Default rule: build the Executable
all: $(TARGET)

# Link object files into the final binary
$(TARGET): $(OBJS)
	$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

# Compile each .cpp file into a .o file
build/%.o: src/%.c
	mkdir -p $(@D)
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

run:
	./TriangleRasterizer

# Remove compiled artifacts
clean:
	rm -rf build $(TARGET)

.PHONY: all clean

-include $(DEPS)

$(info SRCS = $(SRCS))
$(info OBJS = $(OBJS))

