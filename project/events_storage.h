#ifndef MIPT_CPP_EVENTS_STORAGE_H
#define MIPT_CPP_EVENTS_STORAGE_H

#include <filesystem>
#include <vector>

#include "event.h"

class EventsStorage {
public:
    virtual ~EventsStorage() = default;

    [[nodiscard]] virtual std::vector<Event> load() const = 0;
    virtual void save(const std::vector<Event>& events) const = 0;
};

class FileEventStorage final : public EventsStorage {
    std::filesystem::path filePath;

public:
    explicit FileEventStorage(std::filesystem::path path);

    [[nodiscard]] std::vector<Event> load() const override;
    void save(const std::vector<Event>& events) const override;
};

#endif  // MIPT_CPP_EVENTS_STORAGE_H
