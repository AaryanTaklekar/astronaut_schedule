#include "TaskFactory.h"
#include "ScheduleManager.h"
#include "ConflictNotifier.h"
#include <iostream>
#include <sstream>

void printHelp() {
    std::cout << "Commands:\n"
              << " add <title> <start(HH:MM)> <end(HH:MM)> <priority: low|medium|high>\n"
              << " remove <title>\n"
              << " view\n"
              << " complete <title>\n"
              << " help\n"
              << " exit\n";
}

int main() {
    ScheduleManager &manager = ScheduleManager::getInstance();
    ConflictNotifier notifier;
    manager.addObserver(&notifier);

    std::cout << "Astronaut Daily Schedule Organizer (C++)\n";
    printHelp();

    std::string line;
    while (true) {
        std::cout << "\n> ";
        if (!std::getline(std::cin, line)) break;
        std::istringstream iss(line);
        std::string cmd; iss >> cmd;

        try {
            if (cmd == "add") {
                std::string title, start, end, pr;
                iss >> title >> start >> end >> pr;
                auto task = TaskFactory::create(title, start, end, pr);
                manager.addTask(std::move(task));
            } else if (cmd == "remove") {
                std::string title; iss >> title;
                if (!manager.removeTask(title)) std::cout << "Task not found.\n";
            } else if (cmd == "view") {
                manager.listTasks();
            } else if (cmd == "complete") {
                std::string title; iss >> title;
                manager.markCompleted(title);
            } else if (cmd == "help") {
                printHelp();
            } else if (cmd == "exit") {
                std::cout << "Exiting...\n";
                break;
            } else {
                std::cout << "Unknown command. Type 'help'.\n";
            }
        } catch (const std::exception &e) {
            std::cerr << "ERROR: " << e.what() << "\n";
        }
    }
    return 0;
}
