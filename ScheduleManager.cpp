#include "ScheduleManager.h"

ScheduleManager* ScheduleManager::instance = nullptr;

ScheduleManager& ScheduleManager::getInstance() {
    if (!instance) instance = new ScheduleManager();
    return *instance;
}

void ScheduleManager::addObserver(ScheduleObserver* obs) { observers.push_back(obs); }

void ScheduleManager::addTask(std::unique_ptr<Task> task) {
    for (auto &t : tasks) {
        if (task->overlaps(*t)) {
            for (auto o : observers) o->onConflict(*t, *task);
            throw std::invalid_argument("Task conflicts with existing task.");
        }
    }
    for (auto o : observers) o->onTaskAdded(*task);
    tasks.push_back(std::move(task));
    std::sort(tasks.begin(), tasks.end(),
              [](const auto &a, const auto &b){ return a->getStart() < b->getStart(); });
}

bool ScheduleManager::removeTask(const std::string &title) {
    auto it = std::find_if(tasks.begin(), tasks.end(),
                           [&](const std::unique_ptr<Task> &t){ return t->getTitle() == title; });
    if (it != tasks.end()) {
        for (auto o : observers) o->onTaskRemoved(**it);
        tasks.erase(it);
        return true;
    }
    return false;
}

void ScheduleManager::listTasks() {
    if (tasks.empty()) {
        std::cout << "No tasks scheduled.\n";
    } else {
        for (auto &t : tasks) std::cout << t->toString() << "\n";
    }
}

void ScheduleManager::markCompleted(const std::string &title) {
    for (auto &t : tasks) {
        if (t->getTitle() == title) {
            t->markCompleted();
            std::cout << "Marked '" << title << "' as completed.\n";
            return;
        }
    }
    std::cout << "Task not found.\n";
}
