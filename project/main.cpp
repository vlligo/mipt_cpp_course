#include "console_ui.h"
#include "events_storage.h"
#include "planner_service.h"

#include <exception>
#include <memory>
#include <iostream>

int main() {
    try {
        const std::unique_ptr<EventsStorage> storage =
            std::make_unique<FileEventStorage>("events.txt");

        PlannerService planner(storage->load());
        ConsoleUI ui(planner);
        ui.run();
        storage->save(planner.events());
    } catch (const std::exception& error) {
        std::cout << error.what() << std::endl;
        return 1;
    }
    return 0;
}