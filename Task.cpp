#include "Task.h"
#include <iomanip>

Task::Task(const std::string &title, int startMinutes, int endMinutes, Priority p)
    : title(title), startMinutes(startMinutes), endMinutes(endMinutes), priority(p), completed(false) {}

std::string Task::getTitle() const { return title; }
int Task::getStart() const { return startMinutes; }
int Task::getEnd() const { return endMinutes; }
Task::Priority Task::getPriority() const { return priority; }
bool Task::isCompleted() const { return completed; }
void Task::markCompleted() { completed = true; }

bool Task::overlaps(const Task &other) const {
    return startMinutes < other.endMinutes && other.startMinutes < endMinutes;
}

std::string Task::priorityToString(Priority p) {
    switch (p) {
        case Priority::LOW: return "LOW";
        case Priority::MEDIUM: return "MEDIUM";
        case Priority::HIGH: return "HIGH";
    }
    return "UNKNOWN";
}

std::string Task::toString() const {
    auto fmtTime = [](int mins) {
        std::ostringstream oss;
        oss << std::setw(2) << std::setfill('0') << (mins / 60)
            << ":" << std::setw(2) << (mins % 60);
        return oss.str();
    };
    return fmtTime(startMinutes) + " - " + fmtTime(endMinutes) + ": " + title +
        " [" + priorityToString(priority) + "]" + (completed ? " (Completed)" : "");
}
