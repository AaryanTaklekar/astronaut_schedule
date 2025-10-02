#ifndef SCHEDULEOBSERVER_H
#define SCHEDULEOBSERVER_H

#include "Task.h"

class ScheduleObserver {
public:
    virtual void onConflict(const Task &existing, const Task &incoming) = 0;
    virtual void onTaskAdded(const Task &task) = 0;
    virtual void onTaskRemoved(const Task &task) = 0;
    virtual ~ScheduleObserver() = default;
};

#endif
