#ifndef SORTSTRATEGY_H
#define SORTSTRATEGY_H

#include "EventLog.h"
#include <string>

typedef void (*SortFn)(EventLog*);

void insertionSort(const EventLog* log);

void (*getSortFunction(const std::string &name))(const EventLog *log);

#endif