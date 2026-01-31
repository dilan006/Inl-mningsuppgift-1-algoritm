#include <iostream>
#include "Event.h"
#include "EventLog.h"
#include "EventQueue.h"
#include "SortStrategy.h"
#include "AlarmSet.h"

static int timestampCounter = 0;

Event createEvent() {
    Event e{};
    e.timestamp = timestampCounter++;
    e.sensorId = rand() % 3;
    e.type = TEMP;
    e.value = rand() % 100;
    return e;
}

void printEvent(const Event& e) {
    std::cout << "t=" << e.timestamp
              << " sensor=" << e.sensorId
              << " value=" << e.value << "\n";
}

int main() {
    EventLog* log = log_create(4);
    Queue* queue = queue_create(5);
    AlarmSet* alarms = alarm_create(10, 50);

    std::string cmd;
    std::cout << "Event Logger (help)\n";

    while (true) {
        std::cout << "> ";
        std::cin >> cmd;

        if (cmd == "tick") {
            int n;
            std::cin >> n;
            for (int i = 0; i < n; i++) {
                queue_enqueue(queue, createEvent());
                Event e;
                if (queue_dequeue(queue, &e)) {
                    log_append(log, e);
                    alarm_update(alarms, e);
                }
            }
        }
        else if (cmd == "print") {
            for (int i = 0; i < log_size(log); i++)
                printEvent(log_get(log, i));
        }
        else if (cmd == "sort") {
            std::string name;
            std::cin >> name;
            if (void (*fn)(const EventLog *log) = getSortFunction(name)) fn(log);
            else std::cout << "use: sort insertion\n";
        }
        else if (cmd == "find") {
            int id;
            std::cin >> id;
            for (int i = 0; i < log_size(log); i++) {
                Event e = log_get(log, i);
                if (e.sensorId == id)
                    printEvent(e);
            }
        }
        else if (cmd == "alarms") {
            alarm_print(alarms);
        }
        else if (cmd == "help") {
            std::cout <<
                "tick <n>\n"
                "print\n"
                "sort insertion\n"
                "find <id>\n"
                "alarms\n"
                "exit\n";
        }
        else if (cmd == "exit") {
            break;
        }
    }

    alarm_destroy(alarms);
    queue_destroy(queue);
    log_destroy(log);
    return 0;
}