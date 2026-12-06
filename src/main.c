/*
 * main.c
 * Help Desk Ticket Manager
 *
 * Menu-driven console program. Loads tickets from tickets.txt at startup,
 * lets the user add, serve, view and search tickets, and saves the
 * remaining tickets back to the file on exit.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ticket_queue.h"

#define DATA_FILE "tickets.txt"

/* ---------- Input helpers ---------- */

/*
 * Reads one line from the keyboard into buffer and removes the newline.
 * Returns false if input has ended (e.g. Ctrl+D / Ctrl+Z).
 */
static bool read_line(const char prompt[], char buffer[], int size)
{
    printf("%s", prompt);
    if (fgets(buffer, size, stdin) == NULL) {
        return false;
    }

    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    } else {
        /* Line was longer than the buffer: throw away the rest */
        int c;
        while ((c = getchar()) != '\n' && c != EOF) { }
    }
    return true;
}

/*
 * Keeps asking until the user types a whole number between min and max.
 * Returns false if input has ended.
 */
static bool read_int(const char prompt[], int min, int max, int *value)
{
    char buffer[64];
    while (read_line(prompt, buffer, sizeof(buffer))) {
        char extra;
        if (sscanf(buffer, "%d %c", value, &extra) == 1 && *value >= min && *value <= max) {
            return true;
        }
        printf("Please enter a number from %d to %d.\n", min, max);
    }
    return false;
}

/*
 * Keeps asking until the user types non-empty text without commas
 * (commas are used as separators in the data file).
 */
static bool read_text(const char prompt[], char buffer[], int size)
{
    while (read_line(prompt, buffer, size)) {
        if (buffer[0] == '\0') {
            printf("This field cannot be empty.\n");
        } else if (strchr(buffer, ',') != NULL) {
            printf("Please do not use commas.\n");
        } else {
            return true;
        }
    }
    return false;
}

/* ---------- Menu actions ---------- */

static void add_ticket(queue_t *queue)
{
    char name[NAME_LEN];
    char issue[ISSUE_LEN];
    int urgent;

    if (!read_text("Your name: ", name, sizeof(name))) return;
    if (!read_text("Describe the issue: ", issue, sizeof(issue))) return;
    if (!read_int("Is it urgent? (1 = yes, 0 = no): ", 0, 1, &urgent)) return;

    int id = queue->next_id;
    enqueue_ticket(queue, create_ticket(id, name, issue, urgent == 1));
    printf("Ticket #%d added. Tickets waiting: %d\n", id, queue->size);
}

static void serve_next(queue_t *queue)
{
    ticket_t served;
    if (serve_ticket(queue, &served)) {
        printf("Now serving:\n");
        print_ticket(&served);
        printf("Tickets still waiting: %d\n", queue->size);
    } else {
        printf("No tickets to serve. The queue is empty.\n");
    }
}

static void show_next(const queue_t *queue)
{
    const ticket_t *next = peek_ticket(queue);
    if (next != NULL) {
        printf("Next ticket to be served:\n");
        print_ticket(next);
    } else {
        printf("The queue is empty.\n");
    }
}

static void search(const queue_t *queue)
{
    int id;
    if (!read_int("Ticket ID to find: ", 1, 1000000, &id)) return;

    const ticket_t *ticket = find_ticket(queue, id);
    if (ticket == NULL) {
        printf("Ticket #%d is not in the queue.\n", id);
        return;
    }

    /* Work out its position in line */
    int position = 1;
    for (const ticket_t *t = queue->front; t != ticket; t = t->next) {
        position++;
    }
    print_ticket(ticket);
    printf("Position in line: %d of %d\n", position, queue->size);
}

static void show_stats(const queue_t *queue)
{
    int urgent = count_urgent(queue);
    printf("Tickets waiting: %d\n", queue->size);
    printf("  Urgent:        %d\n", urgent);
    printf("  Normal:        %d\n", queue->size - urgent);
}

static void print_menu(void)
{
    printf("\n===== Help Desk Ticket Manager =====\n");
    printf(" 1. Add a ticket\n");
    printf(" 2. Serve next ticket\n");
    printf(" 3. View next ticket\n");
    printf(" 4. View all tickets\n");
    printf(" 5. Search by ticket ID\n");
    printf(" 6. Show statistics\n");
    printf(" 7. Save and quit\n");
}

/* ---------- Program entry point ---------- */

int main(void)
{
    queue_t *queue = create_queue();

    printf("Welcome to the Help Desk Ticket Manager\n");
    int loaded = load_tickets(queue, DATA_FILE);
    if (loaded < 0) {
        printf("No saved tickets found (%s). Starting with an empty queue.\n", DATA_FILE);
    } else {
        printf("Loaded %d ticket(s) from %s.\n", loaded, DATA_FILE);
    }

    int choice = 0;
    while (choice != 7) {
        print_menu();
        if (!read_int("Choose an option (1-7): ", 1, 7, &choice)) {
            choice = 7;     /* input ended: save and quit */
        }

        switch (choice) {
            case 1: add_ticket(queue);   break;
            case 2: serve_next(queue);   break;
            case 3: show_next(queue);    break;
            case 4: print_queue(queue);  break;
            case 5: search(queue);       break;
            case 6: show_stats(queue);   break;
            case 7:                      break;
        }
    }

    int saved = save_tickets(queue, DATA_FILE);
    if (saved < 0) {
        printf("Error: could not save tickets to %s.\n", DATA_FILE);
    } else {
        printf("Saved %d ticket(s) to %s.\n", saved, DATA_FILE);
    }

    free_queue(queue);
    printf("Goodbye!\n");
    return 0;
}
