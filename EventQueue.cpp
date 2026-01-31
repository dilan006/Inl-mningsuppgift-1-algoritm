#include "EventQueue.h"

Queue* queue_create(int capacity) {
    Queue* q = new Queue;
    q->buffer = new Event[capacity];
    q->capacity = capacity;
    q->head = 0;
    q->tail = 0;
    q->count = 0;
    return q;
}

void queue_destroy(const Queue* q) {
    delete[] q->buffer;
    delete q;
}

bool queue_enqueue(Queue* q, Event e) {
    if (q->count == q->capacity) return false;
    q->buffer[q->tail] = e;
    q->tail = (q->tail + 1) % q->capacity;
    q->count++;
    return true;
}

bool queue_dequeue(Queue* q, Event* out) {
    if (q->count == 0) return false;
    *out = q->buffer[q->head];
    q->head = (q->head + 1) % q->capacity;
    q->count--;
    return true;
}