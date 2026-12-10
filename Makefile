CC = cc
SRCS := $(wildcard *.c)
OBJS := $(SRCS:.c=.o)
DEPS := $(OBJS:.o=.d)
TARGET = tetris

# Compiler flags (-MMD -MP tracks .h file changes)
CFLAGS = -Wall -Wextra -fsanitize=address,undefined -MMD -MP
RAYLIB_CFLAGS := $(shell pkg-config --cflags raylib)
RAYLIB_LIBS   := $(shell pkg-config --libs raylib)

.PHONY: all run clean

all: $(TARGET)

# Linking step
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(RAYLIB_LIBS)

# Compilation step
%.o: %.c
	$(CC) $(CFLAGS) $(RAYLIB_CFLAGS) -c $< -o $@

# Build and run the game
run: $(TARGET)
	./$(TARGET)

# Clean up build artifacts
clean:
	rm -f $(OBJS) $(DEPS) $(TARGET)

# Include auto-generated header dependencies
-include $(DEPS)
