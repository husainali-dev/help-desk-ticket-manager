CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -pedantic -g
SRC = src/main.c src/ticket_queue.c

helpdesk: $(SRC) src/ticket_queue.h
	$(CC) $(CFLAGS) -o helpdesk $(SRC)

clean:
	rm -f helpdesk helpdesk.exe
