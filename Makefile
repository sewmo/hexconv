CC = gcc
CFLAGS = -g -Wall -Wextra -pedantic -Iinclude -MMD -MP

SRC = $(wildcard src/*.c)
OBJ = $(patsubst src/%.c, build/%.o, $(SRC))

TARGET = hexconv

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $(TARGET)

build/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@ 

-include $(OBJ:.o=.d)

clean:
	rm -rf build $(TARGET)
	mkdir build

install:
	install -m 755 hexconv /usr/local/bin

uninstall:
	rm -f /usr/local/bin/hexconv
