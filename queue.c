#include "queue.h"

#include <stdlib.h>

// Cada no guarda uma senha (int) e o ponteiro para o proximo no da fila.
struct queue_node {
    int info;
    QueueNode *next;
};

// A fila guarda ponteiros para as duas pontas e a quantidade de elementos.
struct queue {
    QueueNode *first;
    QueueNode *last;
    int size;
};

Queue *q_create(void)
{
    Queue *q = malloc(sizeof *q);
    q->first = NULL;
    q->last = NULL;
    q->size = 0;
    return q;
}

void q_enqueue(Queue *q, int x)
{
    QueueNode *node = malloc(sizeof *node);
    node->info = x;
    node->next = NULL;

    if (q->size == 0) {
        q->first = node;
    } else {
        q->last->next = node;
    }
    q->last = node;
    q->size++;
}

int q_dequeue(Queue *q)
{
    QueueNode *node = q->first;
    int x = node->info;

    q->first = node->next;
    if (q->first == NULL) {   // a fila ficou vazia: o ultimo tambem volta a NULL
        q->last = NULL;
    }
    free(node);
    q->size--;

    return x;
}

int q_size(Queue *q)
{
    return q->size;
}

void q_free(Queue *q)
{
    while (q->size > 0) {
        q_dequeue(q);
    }
    free(q);
}
