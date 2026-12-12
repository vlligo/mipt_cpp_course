#ifndef MIPT_CPP_EVENT_H
#define MIPT_CPP_EVENT_H

#include <chrono>
#include <string>

enum class EventType {
    lesson,
    deadline,
    exam,
    personal
};

enum class Priority {
    low,
    normal,
    high
};

struct EventDetails {
    std::string title;
    EventType type = EventType::lesson;
    std::chrono::sys_days day{};
    Priority priority = Priority::normal;
};

struct Event {
    int id{};
    EventDetails details;
};


int parseId(const std::string& text);
EventType parseType(const std::string& text);
Priority parsePriority(const std::string& text);
std::chrono::sys_days parseDay(const std::string& text);
std::string formatDay(std::chrono::sys_days day);
std::string formatType(EventType type);
std::string formatPriority(Priority priority);

#endif  // MIPT_CPP_EVENT_H
