#ifndef MIPT_CPP_PLANNER_SERVICE_H
#define MIPT_CPP_PLANNER_SERVICE_H

#include "event.h"
#include "repository.h"

#include <vector>
#include <optional>

struct EventFilter {
    std::optional<EventType> type;
    std::optional<Priority> priority;
};

class PlannerService final {
    Repository<Event> repository;
public:
    explicit PlannerService(std::vector<Event>&& events);
    int add(EventDetails details);
    [[nodiscard]] Event get(int id) const;
    void update(int id, EventDetails details);
    void remove(int id);
    [[nodiscard]] const std::vector<Event>& events() const;
    [[nodiscard]] std::vector<Event> select(std::chrono::sys_days first,
                          std::chrono::sys_days last,
                          const EventFilter& filter) const;
    [[nodiscard]] std::vector<Event> selectForDay(std::chrono::sys_days day,
                                             const EventFilter& filter = {}) const;
    [[nodiscard]] std::vector<Event> selectForWeek(std::chrono::sys_days day,
                                              const EventFilter& filter = {}) const;
};


#endif  // MIPT_CPP_PLANNER_SERVICE_H
