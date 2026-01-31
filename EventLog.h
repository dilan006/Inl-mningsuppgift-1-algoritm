#ifndef EVENTLOG_H
#define EVENTLOG_H

#include "Event.h"

struct EventLog {
    Event* data;
    int size;
    int capacity;
};

EventLog* log_create(int capacity);
void log_destroy(const EventLog* log);

void log_append(EventLog* log, Event e);
int log_size(const EventLog* log);
Event log_get(const EventLog* log, int index);

#endif