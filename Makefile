# ── Compiler settings ────────────────────────────────────────
CC      = gcc
CFLAGS  = -Wall -Wextra -O2 -pthread
LDFLAGS = -lm -pthread

# ── Project settings ─────────────────────────────────────────
TARGET  = monitor
SRCS    = main.c config.c matrix.c compute.c stats.c display.c
OBJS    = $(SRCS:.c=.o)

# ── Default target: build everything ─────────────────────────
all: $(TARGET)

# ── Link all object files into the final executable ──────────
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

# ── Compile each .c file into a .o file ──────────────────────
# The % is a wildcard — this rule applies to ANY .c file
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# ── Explicit dependencies ─────────────────────────────────────
# Tell make which headers each file depends on.
# If a .h changes, make recompiles all files that use it.
main.o:    main.c    config.h matrix.h compute.h stats.h display.h
config.o:  config.c  config.h
matrix.o:  matrix.c  matrix.h
compute.o: compute.c compute.h matrix.h
stats.o:   stats.c   stats.h matrix.h
display.o: display.c display.h stats.h config.h

# ── Utility targets ───────────────────────────────────────────
clean:
	rm -f $(OBJS) $(TARGET)

# Run with default settings
run: $(TARGET)
	./$(TARGET) 4 1000

# Show how to use the program
help:
	@echo "Usage: ./$(TARGET) <nThreads> <matrixSize> [verbose]"
	@echo "Example: ./$(TARGET) 4 10000"
	@echo "Example: ./$(TARGET) 2 100 1   (verbose mode)"

.PHONY: all clean run help
