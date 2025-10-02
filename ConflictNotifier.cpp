#include "ConflictNotifier.h"

void ConflictNotifier::onConflict(const Task &existing, const Task &incoming) {
    std::cerr << "ERROR: Task '" << incoming.getTitle()
              << "' conflicts with existing task '" << existing.getTitle() << "'.\n";
}
void ConflictNotifier::onTaskAdded(const Task &task) {
    std::cout << "Task added: " << task.getTitle() << "\n";
}
void ConflictNotifier::onTaskRemoved(const Task &task) {
    std::cout << "Task removed: " << task.getTitle() << "\n";
}
