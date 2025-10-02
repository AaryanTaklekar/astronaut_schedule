#ifndef TASK_H
#define TASK_H

#include <string>
#include <sstream>

class Task {
public:
    enum class Priority { LOW, MEDIUM, HIGH };

private:
    std::string title;
    int startMinutes;
    int endMinutes;
    Priority priority;
    bool completed;

public:
    Task(const std::string &title, int startMinutes, int endMinutes, Priority p);

    std::string getTitle() const;
    int getStart() const;
    int getEnd() const;
    Priority getPriority() const;
    bool isCompleted() const;
    void markCompleted();
    bool overlaps(const Task &other) const;
    static std::string priorityToString(Priority p);
    std::string toString() const;
};

#endif
