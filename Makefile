CC = gcc
CFLAGS = -Wall -Wextra -g

build: main.c browser.c
	$(CC) $(CFLAGS) main.c browser.c -o tema1

run: tema1
	./tema1

clean:
	rm -f tema1

.PHONY: all clean