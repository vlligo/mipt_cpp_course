#include "planner_service.h"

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
