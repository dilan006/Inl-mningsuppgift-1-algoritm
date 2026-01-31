#ifndef ALARMSET_H
#define ALARMSET_H

#include "Event.h"

struct AlarmSet {
    int* sensors;
    int size;
    int capacity;
    int threshold;
};

AlarmSet* alarm_create(int capacity, int threshold);
void alarm_destroy(const AlarmSet* a);

void alarm_update(AlarmSet* a, const Event& e);
void alarm_print(const AlarmSet* a);

#endif