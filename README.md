# Campus Management System

A C++17 course project that applies four design patterns to a small campus system:

| Pattern | Where | What it does |
|:--|:--|:--|
| Observer | `Course` (subject), `Student` (observer) | Enrolled students are notified when a course's schedule changes |
| Simple Factory | `NotificationFactory` | Builds the Email, SMS or In-App channel each student prefers |
| Decorator | `NotificationDecorator`, `ImportantNotificationDecorator`, `TimestampNotificationDecorator` | Marks messages important and timestamps them |
| Strategy | `BookingManager`, `Regular/Instructor/SpecialEventBookingStrategy` | Applies a different set of rules to each kind of room booking |

The same program serves a local web interface (`campus management system/web/`) whose every rule lives in C++.

## Build

Visual Studio: open `campus management system.sln` and build (C++17 is set for every configuration).

MinGW (g++):

```sh
cd "campus management system"
g++ -std=c++17 -O2 -static *.cpp -o campus.exe -lws2_32
```

## Run

```sh
campus.exe              # starts the web interface at http://localhost:8080 and opens the browser
campus.exe --no-browser # same, without opening a browser
campus.exe --demo       # runs the report's test scenarios in the console
```

Run it from the `campus management system` folder so it finds `web/`.

## Report

`papers/campus-management-system-report/` holds the project report (PDF and Word) with UML class and sequence
diagrams and screenshots of the interface. `diagrams/diagrams.py` redraws every diagram and
`diagrams/capture_screenshots.py` retakes the screenshots from the running program.

## Team

Seif Eddin Adham (192200119), Jad Sherif (192200134), Seif Waleed (192200015), Mohab Ahmed (192200017),
Fares ElSayed (192200059). Supervised by Dr. Marwa Ahmed and Rahma Ali (Teaching Assistant).
