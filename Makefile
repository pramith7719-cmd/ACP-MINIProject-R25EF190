# Makefile - ACP Mini Project
# Name: Pramith | Roll No: R25EF190

CC      = gcc
CFLAGS  = -Wall -Wextra -std=c99 -Iinclude
TARGET  = ascii_editor
SRCDIR  = src
SRCS    = $(SRCDIR)/main.c \
          $(SRCDIR)/canvas.c \
          $(SRCDIR)/shapes.c \
          $(SRCDIR)/fileio.c \
          $(SRCDIR)/undo.c
OBJS    = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^
	@echo "Build successful: ./$(TARGET)"

$(SRCDIR)/%.o: $(SRCDIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(SRCDIR)/*.o $(TARGET) *.txt

run: all
	./$(TARGET)

.PHONY: all clean run
