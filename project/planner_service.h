#ifndef MIPT_CPP_PLANNER_SERVICE_H
#define MIPT_CPP_PLANNER_SERVICE_H

#include "event.h"
#include "repository.h"

#include <vector>
#include <optional>

class PlannerService final {
    Repository<Event> repository;
public:
    explicit PlannerService(std::vector<Event>&& events);
    int add(EventDetails details);
    [[nodiscard]] Event get(int id) const;
    void update(int id, EventDetails details);
    void remove(int id);
    [[nodiscard]] const std::vector<Event>& events() const;
};

struct EventFilter {
    std::optional<EventType> type;
    std::optional<Priority> priority;
};

#endif  // MIPT_CPP_PLANNER_SERVICE_H
