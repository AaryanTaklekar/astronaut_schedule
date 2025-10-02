#ifndef SCHEDULEMANAGER_H
#define SCHEDULEMANAGER_H

#include "Task.h"
#include "ScheduleObserver.h"
#include <vector>
#include <memory>
#include <algorithm>

class ScheduleManager {
private:
    std::vector<std::unique_ptr<Task>> tasks;
    std::vector<ScheduleObserver*> observers;
    static ScheduleManager* instance;
    ScheduleManager() {}
public:
    static ScheduleManager& getInstance();
    void addObserver(ScheduleObserver* obs);
    void addTask(std::unique_ptr<Task> task);
    bool removeTask(const std::string &title);
    void listTasks();
    void markCompleted(const std::string &title);
};

#endif
