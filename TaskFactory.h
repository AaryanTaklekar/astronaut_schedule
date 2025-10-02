#ifndef TASKFACTORY_H
#define TASKFACTORY_H

#include "Task.h"
#include <memory>

class TaskFactory {
public:
    static std::unique_ptr<Task> create(const std::string &title,
                                        const std::string &startStr,
                                        const std::string &endStr,
                                        const std::string &priorityStr);
private:
    static int parseTime(const std::string &t);
};

#endif
