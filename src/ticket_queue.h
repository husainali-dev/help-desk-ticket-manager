/*
 * ticket_queue.h
 * Help Desk Ticket Manager
 *
 * Data structures and function declarations for a linked-list queue
 * of help desk support tickets. Urgent tickets are placed ahead of
 * normal tickets, but stay in arrival order among themselves.
 */

#ifndef TICKET_QUEUE_H
#define TICKET_QUEUE_H

#include <stdbool.h>

#define NAME_LEN  50
#define ISSUE_LEN 100

/* One support ticket (a node in the linked list) */
typedef struct ticket {
    int id;                    /* unique ticket number (> 0)          */
    char name[NAME_LEN];       /* name of the person who submitted it */
    char issue[ISSUE_LEN];     /* short description of the problem   */
    bool urgent;               /* true = urgent, false = normal       */
    struct ticket *next;       /* next ticket in the queue            */
} ticket_t;

/* The queue itself */
typedef struct queue {
    ticket_t *front;           /* next ticket to be served            */
    ticket_t *rear;            /* most recently added ticket          */
    int size;                  /* number of tickets waiting           */
    int next_id;               /* ID to give the next new ticket      */
} queue_t;

/* Creating and destroying */
queue_t  *create_queue(void);
ticket_t *create_ticket(int id, const char name[], const char issue[], bool urgent);
void      free_queue(queue_t *queue);

/* Core queue operations */
void enqueue_ticket(queue_t *queue, ticket_t *ticket);
bool serve_ticket(queue_t *queue, ticket_t *served);
const ticket_t *peek_ticket(const queue_t *queue);

/* Searching and statistics */
ticket_t *find_ticket(const queue_t *queue, int id);
int       count_urgent(const queue_t *queue);

/* Output */
void print_ticket(const ticket_t *ticket);
void print_queue(const queue_t *queue);

/* File input/output */
int load_tickets(queue_t *queue, const char filename[]);
int save_tickets(const queue_t *queue, const char filename[]);

#endif
