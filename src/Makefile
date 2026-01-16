CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11
CPPCHECK = cppcheck --enable=all --suppress=missingIncludeSystem

BUILD_DIR = ../build

OBJS =  $(wildcard math_operations/*.c) \
        $(wildcard data_structures/*.c) \
        $(wildcard parsing/*.c) \
        $(wildcard computation/*.c) \
        $(wildcard visualization/*.c) \
		graph.c

TARGET = graph

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(BUILD_DIR)/$@ $^

launch:
	$(BUILD_DIR)/$(TARGET)

clean:
	rm -rf $(BUILD_DIR)/$(TARGET)

format:
	clang-format  -i -style=file:../materials/linters/.clang-format *.c **/*.c **/*.h
	 
leaks: 
	leaks -atExit -- $(BUILD_DIR)/$(TARGET)

cppcheck:
	$(CPPCHECK) ../src/