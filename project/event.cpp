#include "event.h"

#include <climits>
#include <stdexcept>

int parseId(const std::string& text) {
    if (text.empty()) {
        throw std::invalid_argument("Event ID is empty.");
    }
    int id = 0;
    for (const char it : text) {
        if ('0' <= it && it <= '9') {
            if (id > INT_MAX / 10 || id * 10 > INT_MAX - (it - '0')) {
                throw std::invalid_argument("Event ID is too large.");
            }
            id *= 10;
            id += it - '0';
        } else {
            throw std::invalid_argument("Event ID contains invalid characters.");
        }
    }
    if (id == 0) {
        throw std::invalid_argument("Event ID must be positive.");
    }
    return id;
}

EventType parseType(const std::string& text) {
    std::string label =  text;
    for (char& ch : label) {
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    }
    if (label == "lesson") {
        return EventType::lesson;
    }
    if (label == "deadline") {
        return EventType::deadline;
    }
    if (label == "exam") {
        return EventType::exam;
    }
    if (label == "personal") {
        return EventType::personal;
    }
    throw std::invalid_argument("Unknown event type.");
}

Priority parsePriority(const std::string& text) {
    std::string label =  text;
    for (char& ch : label) {
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    }
    if (label == "low") {
        return Priority::low;
    }
    if (label == "normal") {
        return Priority::normal;
    }
    if (label == "high") {
        return Priority::high;
    }
    throw std::invalid_argument("Unknown priority.");
}

std::chrono::sys_days parseDay(const std::string& text) {
    if (text.size() != 10 || text[4] != '-' || text[7] != '-') {
        throw std::invalid_argument("Date must use YYYY-MM-DD format.");
    }
    const std::string digits = text.substr(0, 4) + text.substr(5, 2) + text.substr(8, 2);
    for (const char digit : digits) {
        if (digit < '0' || digit > '9') {
            throw std::invalid_argument("Date fields must contain only digits.");
        }
    }
    int year = 0;
    for (int i = 0; i < 4; ++i) {
        year = year * 10 + (text[i] - '0');
    }
    const int month = (text[5] - '0') * 10 + (text[6] - '0');
    const int day = (text[8] - '0') * 10 + (text[9] - '0');
    const std::chrono::year_month_day date{
        std::chrono::year{year},
        std::chrono::month{static_cast<unsigned int>(month)},
        std::chrono::day{static_cast<unsigned int>(day)}
    };
    if (!date.ok()) {
        throw std::invalid_argument("Invalid calendar date.");
    }
    return std::chrono::sys_days{date};
}

std::string formatDay(const std::chrono::sys_days day) {
    const std::chrono::year_month_day date{day};
    std::ostringstream result;
    result << std::setfill('0')
           << std::setw(4) << static_cast<int>(date.year())
           << '-' << std::setw(2) << static_cast<unsigned>(date.month())
           << '-' << std::setw(2) << static_cast<unsigned>(date.day());
    return result.str();
}

std::string formatType(const EventType type) {
    switch (type) {
        case EventType::lesson:
            return "lesson";
        case EventType::deadline:
            return "deadline";
        case EventType::exam:
            return "exam";
        case EventType::personal:
            return "personal";
    }
    throw std::invalid_argument("Unknown event type.");
}

std::string formatPriority(const Priority priority) {
    switch (priority) {
        case Priority::low:
            return "low";
        case Priority::normal:
            return "normal";
        case Priority::high:
            return "high";
    }
    throw std::invalid_argument("Unknown priority.");
}
