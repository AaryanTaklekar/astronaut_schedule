#ifndef CONFLICTNOTIFIER_H
#define CONFLICTNOTIFIER_H

#include "ScheduleObserver.h"
#include <iostream>

class ConflictNotifier : public ScheduleObserver {
public:
    void onConflict(const Task &existing, const Task &incoming) override;
    void onTaskAdded(const Task &task) override;
    void onTaskRemoved(const Task &task) override;
};

#endif
