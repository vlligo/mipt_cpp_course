#include "events_storage.h"

#include <fstream>
#include <sstream>
#include <unordered_set>
#include <utility>

FileEventStorage::FileEventStorage(std::filesystem::path path) : filePath(std::move(path)) {}

static Event readEvent(const std::string& line) {
    std::istringstream input(line);
    std::string id, day, type, priority, title;
    if (!(input >> id >> day >> type >> priority)) {
        throw std::invalid_argument("Missing event fields.");
    }
    if (input.get() != ' ' || !std::getline(input, title)) {
        throw std::invalid_argument("Event title is missing.");
    }
    if (title.empty()) {
        throw std::invalid_argument("Event title is empty.");
    }
    return Event(
        parseId(id),
        EventDetails(std::move(title), parseType(type), parseDay(day), parsePriority(priority))
    );
}

std::vector<Event> FileEventStorage::load() const {
    if (!std::filesystem::exists(filePath)) {
        return {};
    }
    if (std::filesystem::is_directory(filePath)) {
        throw std::invalid_argument("Expected a file, got a directory.");
    }
    std::ifstream input(filePath);
    if (!input) {
        throw std::runtime_error("Could not open the events file.");
    }
    std::vector<Event> events;
    std::unordered_set<int> ids;
    std::string line;
    while (std::getline(input, line)) {
        Event event = readEvent(line);
        if (ids.contains(event.id)) {
            throw std::runtime_error("Even id is not unique.");
        }
        ids.insert(event.id);
        events.push_back(std::move(event));
    }
    if (input.bad() || !input.eof()) {
        throw std::runtime_error("Could not finish reading the events file.");
    }
    return events;
}

void FileEventStorage::save(const std::vector<Event>& events) const {
    auto tempPath = filePath;
    tempPath += ".tmp";
    std::ofstream output(tempPath);
    if (!output) {
        throw std::runtime_error("Could not open a temporary file.");
    }
    for (const Event& event : events) {
        output << event.id << ' '
               << formatDay(event.details.day) << ' '
               << formatType(event.details.type) << ' '
               << formatPriority(event.details.priority) << ' '
               << event.details.title << std::endl;
    }
    output.close();
    if (!output) {
        throw std::runtime_error("Could not finish writing to the events file.");
    }
    std::filesystem::rename(tempPath, filePath);
}
