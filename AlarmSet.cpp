#include "AlarmSet.h"
#include <iostream>

static bool contains(const AlarmSet* a, int sensorId) {
    for (int i = 0; i < a->size; i++)
        if (a->sensors[i] == sensorId)
            return true;
    return false;
}

static void removeSensor(AlarmSet* a, int sensorId) {
    for (int i = 0; i < a->size; i++) {
        if (a->sensors[i] == sensorId) {
            a->sensors[i] = a->sensors[a->size - 1];
            a->size--;
            return;
        }
    }
}

AlarmSet* alarm_create(int capacity, int threshold) {
    AlarmSet* a = new AlarmSet;
    a->sensors = new int[capacity];
    a->size = 0;
    a->capacity = capacity;
    a->threshold = threshold;
    return a;
}

void alarm_destroy(const AlarmSet* a) {
    delete[] a->sensors;
    delete a;
}

void alarm_update(AlarmSet* a, const Event& e) {
    if (e.type != TEMP) return;

    if (e.value > a->threshold) {
        if (!contains(a, e.sensorId) && a->size < a->capacity)
            a->sensors[a->size++] = e.sensorId;
    } else {
        removeSensor(a, e.sensorId);
    }
}

void alarm_print(const AlarmSet* a) {
    std::cout << "Active alarms: ";
    if (a->size == 0) std::cout << "none";
    for (int i = 0; i < a->size; i++)
        std::cout << a->sensors[i] << " ";
    std::cout << "\n";
}