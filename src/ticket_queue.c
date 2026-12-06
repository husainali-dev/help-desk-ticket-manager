/*
 * ticket_queue.c
 * Help Desk Ticket Manager
 *
 * Implementation of the ticket queue: creating tickets, adding and
 * serving them, searching, statistics, and loading/saving to a file.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "ticket_queue.h"

/* Creates a new, empty queue. */
queue_t *create_queue(void)
{
    queue_t *queue = malloc(sizeof(queue_t));
    assert(queue != NULL);

    queue->front = NULL;
    queue->rear = NULL;
    queue->size = 0;
    queue->next_id = 1;
    return queue;
}

/* Allocates a new ticket node and fills in its fields. */
ticket_t *create_ticket(int id, const char name[], const char issue[], bool urgent)
{
    ticket_t *ticket = malloc(sizeof(ticket_t));
    assert(ticket != NULL);

    ticket->id = id;
    /* strncpy + manual terminator so long input can never overflow */
    strncpy(ticket->name, name, NAME_LEN - 1);
    ticket->name[NAME_LEN - 1] = '\0';
    strncpy(ticket->issue, issue, ISSUE_LEN - 1);
    ticket->issue[ISSUE_LEN - 1] = '\0';
    ticket->urgent = urgent;
    ticket->next = NULL;
    return ticket;
}

/*
 * Adds a ticket to the queue.
 *  - Normal tickets go to the rear.
 *  - Urgent tickets go after the last urgent ticket (ahead of every
 *    normal ticket), so urgent tickets are still served in arrival order.
 */
void enqueue_ticket(queue_t *queue, ticket_t *ticket)
{
    ticket->next = NULL;

    /* Keep next_id ahead of every ID in the queue */
    if (ticket->id >= queue->next_id) {
        queue->next_id = ticket->id + 1;
    }

    /* Case 1: empty queue */
    if (queue->front == NULL) {
        queue->front = ticket;
        queue->rear = ticket;
    }
    /* Case 2: normal ticket -> add at the rear */
    else if (!ticket->urgent) {
        queue->rear->next = ticket;
        queue->rear = ticket;
    }
    /* Case 3: urgent ticket and the front ticket is normal -> new front */
    else if (!queue->front->urgent) {
        ticket->next = queue->front;
        queue->front = ticket;
    }
    /* Case 4: urgent ticket -> insert after the last urgent ticket */
    else {
        ticket_t *current = queue->front;
        while (current->next != NULL && current->next->urgent) {
            current = current->next;
        }
        ticket->next = current->next;
        current->next = ticket;
        if (ticket->next == NULL) {
            queue->rear = ticket;   /* it was added at the very end */
        }
    }

    queue->size++;
}

/*
 * Removes the ticket at the front of the queue.
 * Copies its information into *served and returns true.
 * Returns false if the queue is empty.
 */
bool serve_ticket(queue_t *queue, ticket_t *served)
{
    if (queue->front == NULL) {
        return false;
    }

    ticket_t *old_front = queue->front;
    *served = *old_front;          /* copy the data out */
    served->next = NULL;

    queue->front = old_front->next;
    if (queue->front == NULL) {    /* queue is now empty */
        queue->rear = NULL;
    }

    free(old_front);
    queue->size--;
    return true;
}

/* Returns the next ticket to be served without removing it (NULL if empty). */
const ticket_t *peek_ticket(const queue_t *queue)
{
    return queue->front;
}

/* Searches for a ticket by ID. Returns its address, or NULL if not found. */
ticket_t *find_ticket(const queue_t *queue, int id)
{
    for (ticket_t *current = queue->front; current != NULL; current = current->next) {
        if (current->id == id) {
            return current;
        }
    }
    return NULL;
}

/* Counts how many urgent tickets are waiting. */
int count_urgent(const queue_t *queue)
{
    int count = 0;
    for (ticket_t *current = queue->front; current != NULL; current = current->next) {
        if (current->urgent) {
            count++;
        }
    }
    return count;
}

/* Prints one ticket. */
void print_ticket(const ticket_t *ticket)
{
    printf("  #%-4d %-7s %-15s %s\n",
           ticket->id,
           ticket->urgent ? "URGENT" : "normal",
           ticket->name,
           ticket->issue);
}

/* Prints every ticket in the order they will be served. */
void print_queue(const queue_t *queue)
{
    printf("------------------------------------------------------------\n");
    if (queue->front == NULL) {
        printf("  The queue is empty.\n");
    } else {
        printf("  %-5s %-7s %-15s %s\n", "ID", "Type", "Name", "Issue");
        for (ticket_t *current = queue->front; current != NULL; current = current->next) {
            print_ticket(current);
        }
    }
    printf("------------------------------------------------------------\n");
}

/*
 * Loads tickets from a text file. Each line has the format:
 *     id,name,priority,issue
 * where priority is U (urgent) or N (normal). Example:
 *     101,Alex,N,Cannot connect to Wi-Fi
 *
 * Invalid lines are skipped with a message.
 * Returns the number of tickets loaded, or -1 if the file could not be opened.
 */
int load_tickets(queue_t *queue, const char filename[])
{
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return -1;
    }

    char line[256];
    int line_number = 0;
    int loaded = 0;

    while (fgets(line, sizeof(line), file) != NULL) {
        line_number++;

        /* Skip blank lines */
        if (line[0] == '\n' || line[0] == '\r' || line[0] == '\0') {
            continue;
        }

        int id;
        char name[NAME_LEN];
        char priority;
        char issue[ISSUE_LEN];

        int fields = sscanf(line, "%d,%49[^,],%c,%99[^\r\n]", &id, name, &priority, issue);

        /* Validate the line */
        if (fields != 4 || id <= 0 || (priority != 'U' && priority != 'N')) {
            printf("Line %d is invalid and was skipped.\n", line_number);
            continue;
        }
        if (find_ticket(queue, id) != NULL) {
            printf("Line %d has a duplicate ticket ID (%d) and was skipped.\n", line_number, id);
            continue;
        }

        enqueue_ticket(queue, create_ticket(id, name, issue, priority == 'U'));
        loaded++;
    }

    fclose(file);
    return loaded;
}

/*
 * Saves every waiting ticket back to the file (same format as load_tickets),
 * in the order they will be served.
 * Returns the number of tickets saved, or -1 if the file could not be opened.
 */
int save_tickets(const queue_t *queue, const char filename[])
{
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        return -1;
    }

    int saved = 0;
    for (ticket_t *current = queue->front; current != NULL; current = current->next) {
        fprintf(file, "%d,%s,%c,%s\n",
                current->id, current->name, current->urgent ? 'U' : 'N', current->issue);
        saved++;
    }

    fclose(file);
    return saved;
}

/* Frees every ticket and then the queue itself. */
void free_queue(queue_t *queue)
{
    ticket_t *current = queue->front;
    while (current != NULL) {
        ticket_t *next = current->next;
        free(current);
        current = next;
    }
    free(queue);
}
