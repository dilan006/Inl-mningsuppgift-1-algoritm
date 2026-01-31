#include "EventLog.h"

EventLog* log_create(int capacity) {
    EventLog* log = new EventLog;
    log->data = new Event[capacity];
    log->size = 0;
    log->capacity = capacity;
    return log;
}

void log_destroy(const EventLog* log) {
    delete[] log->data;
    delete log;
}

void log_append(EventLog* log, Event e) {
    if (log->size == log->capacity) {
        log->capacity *= 2;
        Event* newData = new Event[log->capacity];
        for (int i = 0; i < log->size; i++)
            newData[i] = log->data[i];
        delete[] log->data;
        log->data = newData;
    }
    log->data[log->size++] = e;
}

int log_size(const EventLog* log) {
    return log->size;
}

Event log_get(const EventLog* log, int index) {
    return log->data[index];
}