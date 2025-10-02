#include "TaskFactory.h"
#include <sstream>
#include <stdexcept>

std::unique_ptr<Task> TaskFactory::create(const std::string &title,
                                          const std::string &startStr,
                                          const std::string &endStr,
                                          const std::string &priorityStr) {
    int startMins = parseTime(startStr);
    int endMins = parseTime(endStr);
    if (startMins >= endMins) throw std::invalid_argument("Start time must be before end time.");

    Task::Priority pr;
    if (priorityStr == "low") pr = Task::Priority::LOW;
    else if (priorityStr == "medium") pr = Task::Priority::MEDIUM;
    else if (priorityStr == "high") pr = Task::Priority::HIGH;
    else throw std::invalid_argument("Invalid priority. Use low|medium|high.");

    return std::make_unique<Task>(title, startMins, endMins, pr);
}

int TaskFactory::parseTime(const std::string &t) {
    int h, m;
    char c;
    std::istringstream iss(t);
    if (!(iss >> h >> c >> m) || c != ':' || h < 0 || h > 23 || m < 0 || m > 59)
        throw std::invalid_argument("Invalid time format. Use HH:MM (24-hour).");
    return h * 60 + m;
}
