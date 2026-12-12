#include "console_ui.h"

#include <iostream>

ConsoleUI::ConsoleUI(PlannerService& planner_) : planner(planner_) {}

EventDetails ConsoleUI::readDetails() {
    std::string title, type, day, priority;
    std::cout << "Title: ";
    if (!std::getline(std::cin, title)) {
        throw std::runtime_error("Could not read event title.");
    }
    std::cout << "Type (lesson, deadline, exam, personal): ";
    if (!std::getline(std::cin, type)) {
        throw std::runtime_error("Could not read event type.");
    }
    std::cout << "Date (YYYY-MM-DD): ";
    if (!std::getline(std::cin, day)) {
        throw std::runtime_error("Could not read event date.");
    }
    std::cout << "Priority (low, normal, high): ";
    if (!std::getline(std::cin, priority)) {
        throw std::runtime_error("Could not read event priority.");
    }
    if (title.empty()) {
        throw std::runtime_error("Empty event title.");
    }
    return EventDetails(std::move(title), parseType(type), parseDay(day), parsePriority(priority));
}

EventFilter ConsoleUI::readFilter() {
    EventFilter filter;
    std::string text;
    std::cout << "Type (lesson, deadline, exam, personal, or leave blank for any): ";
    if (!std::getline(std::cin, text)) {
        throw std::runtime_error("Could not read the type filter.");
    }
    if (!text.empty()) {
        filter.type = parseType(text);
    }
    std::cout << "Priority (low, normal, high, or leave blank for any): ";
    if (!std::getline(std::cin, text)) {
        throw std::runtime_error("Could not read the priority filter.");
    }
    if (!text.empty()) {
        filter.priority = parsePriority(text);
    }
    return filter;
}

void ConsoleUI::showEvents(const std::vector<Event>& events) {
    if (events.empty()) {
        std::cout << "No events found." << std::endl;
        return;
    }
    for (const Event& event : events) {
        std::cout << event.id << " | "
                  << formatDay(event.details.day) << " | "
                  << formatType(event.details.type) << " | "
                  << formatPriority(event.details.priority) << " | "
                  << event.details.title << std::endl;
    }
}

void ConsoleUI::run() const {
    std::string choice;
    while (true) {
        std::cout << "0. Exit" << std::endl
                    << "1. Add event" << std::endl
                    << "2. Edit event" << std::endl
                    << "3. Delete event" << std::endl
                    << "4. Show day" << std::endl
                    << "5. Show week" << std::endl
                    << "Type in your choice: ";
        if (!std::getline(std::cin, choice) || choice == "0") {
            return;
        }
        try {
            if (choice == "1") {
                const int id = planner.add(readDetails());
                std::cout << "Added event " << id << std::endl;
            } else if (choice == "2" || choice == "3") {
                std::cout << "Event ID: ";
                std::string text;
                if (!std::getline(std::cin, text)) {
                    throw std::runtime_error("Event ID not found.");
                }
                const int id = parseId(text);
                if (choice == "2") {
                    planner.update(id, readDetails());
                    std::cout << "Updated event " << id << std::endl;
                } else {
                    planner.remove(id);
                    std::cout << "Removed event " << id << std::endl;
                }
            } else if (choice == "4" || choice == "5") {
                std::cout << "Date (YYYY-MM-DD): ";
                std::string text;
                if (!std::getline(std::cin, text)) {
                    throw std::runtime_error("Date not found.");
                }
                const auto day = parseDay(text);
                const auto filter = readFilter();
                if (choice == "4") {
                    showEvents(planner.selectForDay(day, filter));
                } else {
                    showEvents(planner.selectForWeek(day, filter));
                }
            } else {
                throw std::runtime_error("Unknown choice.");
            }
        } catch (const std::exception& error) {
            std::cout << error.what() << std::endl;
        }
    }
}
