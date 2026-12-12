# The scheduler

A console app to plan your lessons, deadlines, exams and personal events.

## Build and run

To compile an app and use it, run these commands from the root directory of this project.
```bash
g++ -std=c++20 main.cpp event.cpp planner_service.cpp console_ui.cpp events_storage.cpp \
    -o scheduler
./scheduler
```

## Usage example
In a usage fragment shown below a calculus exam was scheduled on the 11th of January 2027.
```
0. Exit
1. Add event
2. Edit event
3. Delete event
4. Show day
5. Show week
Type in your choice: 1
Title: Calculus exam
Type (lesson, deadline, exam, personal): exam
Date (YYYY-MM-DD): 2027-01-11
Priority (low, normal, high): high
Added event 1
0. Exit
1. Add event
2. Edit event
3. Delete event
4. Show day
5. Show week
Type in your choice: 0

```
And then in a separate run you can load a planned exam.
```
0. Exit
1. Add event
2. Edit event
3. Delete event
4. Show day
5. Show week
Type in your choice: 5
Date (YYYY-MM-DD): 2027-01-14
Type (lesson, deadline, exam, personal, or leave blank for any): 
Priority (low, normal, high, or leave blank for any): 
1 | 2027-01-11 | exam | high | Calculus exam
0. Exit
1. Add event
2. Edit event
3. Delete event
4. Show day
5. Show week
Type in your choice: 0

```

## Architecture

- `ConsoleUI` handles terminal input and output.
- `PlannerService` assigns IDs and manages events and calendar views.
- `Repository<T>` stores events. `selectItems` and `sortItemsBy` function are templates to select and sort.
- `EventsStorage` is a storage interface. `FileEventStorage` derives from it and focuses on reading and writing to the file.