#include "SortStrategy.h"

void insertionSort(const EventLog* log) {
    for (int i = 1; i < log->size; i++) {
        Event key = log->data[i];
        int j = i - 1;

        while (j >= 0 && log->data[j].timestamp > key.timestamp) {
            log->data[j + 1] = log->data[j];
            j--;
        }
        log->data[j + 1] = key;
    }
}

void (*getSortFunction(const std::string &name))(const EventLog *log) {
    if (name == "insertion")
        return insertionSort;
    return nullptr;
}