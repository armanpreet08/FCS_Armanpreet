COMPILER = gcc
FLAGS = -Wall -O2
TARGET = welcome

all: $(TARGET)

$(TARGET): welcome.c
	$(COMPILER) $(FLAGS) welcome.c -o $(TARGET)

execute: $(TARGET)
	./$(TARGET)

cleanup:
	rm -f $(TARGET)
