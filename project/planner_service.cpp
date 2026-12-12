#include "planner_service.h"
#include "algorithms.h"

#include <utility>

PlannerService::PlannerService(std::vector<Event>&& events) : repository(std::move(events)) {}

int PlannerService::add(EventDetails details) {
    int maxId = 0;
    for (const Event& event : repository.getItems()) {
        if (event.id > maxId) {
            maxId = event.id;
        }
    }
    const int newId = maxId + 1;
    repository.add(Event(newId, std::move(details)));
    return newId;
}

Event PlannerService::get(const int id) const {
    return repository.get(id);
}

void PlannerService::update(const int id, EventDetails details) {
    repository.replace(Event(id, std::move(details)));
}

void PlannerService::remove(const int id) {
    repository.remove(id);
}

const std::vector<Event>& PlannerService::events() const {
    return repository.getItems();
}

std::vector<Event> PlannerService::select(std::chrono::sys_days first,
                                          std::chrono::sys_days last,
                                          const EventFilter& filter) const {
    auto selected = selectItems(repository.getItems(), [first, last, &filter](const Event& event) {
        const auto& details = event.details;
        return details.day >= first && details.day <= last &&
               (!filter.type || details.type == *filter.type) &&
               (!filter.priority || details.priority == *filter.priority);
    });
    sortItemsBy(selected, [](const Event& event) {
        return std::make_pair(event.details.day, event.id);
    });
    return selected;
}

std::vector<Event> PlannerService::selectForDay(const std::chrono::sys_days day,
                                               const EventFilter& filter) const {
    return select(day, day, filter);
}

std::vector<Event> PlannerService::selectForWeek(const std::chrono::sys_days day,
                                                const EventFilter& filter) const {
    const auto weekday = std::chrono::weekday(day).iso_encoding();
    const auto monday = day - std::chrono::days(weekday - 1);
    const auto sunday = monday + std::chrono::days(6);
    return select(monday, sunday, filter);
}
