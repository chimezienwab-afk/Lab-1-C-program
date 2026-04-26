# list/Makefile
#
# Makefile for list implementation and test file.
#
# <Author>
list: list.c main.c
	gcc list.c main.c -o list
# The compiler to use
CC = gcc
# Compiler flags: -Wall shows all warnings, -g adds debugging info
CFLAGS = -Wall -g

# The target executable name
TARGET = list

# The default rule
all: $(TARGET)

# How to build the 'list' executable. 
# Note: The indented lines MUST use a Tab, not spaces!
$(TARGET): main.c list.c
	$(CC) $(CFLAGS) -o $(TARGET) main.c list.c

# Rule to clean up compiled files
clean:
	rm -f $(TARGET)