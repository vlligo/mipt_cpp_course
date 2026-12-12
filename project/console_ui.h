#ifndef MIPT_CPP_CONSOLE_UI_H
#define MIPT_CPP_CONSOLE_UI_H

#include "planner_service.h"

class ConsoleUI final {
    PlannerService& planner;

public:
    explicit ConsoleUI(PlannerService& planner_);
    static EventDetails readDetails();
    void run() const;

private:
    static EventFilter readFilter();
    static void showEvents(const std::vector<Event>& events);
};


#endif  // MIPT_CPP_CONSOLE_UI_H
