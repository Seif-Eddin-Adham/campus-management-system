# Product

<!-- impeccable:product-schema 1 -->

## Platform

web

## Stack

Plain HTML/CSS/JS served by the C++ program itself, which runs a local web server (cpp-httplib, single header). The page calls the C++ domain logic over a small JSON API on http://localhost:8080. No front-end framework, no build step. The C++ project still builds in Visual Studio (C++17).

## Users

The project team (five students) presenting their Software Design Patterns course project to their TA and doctor during the project discussion. The examiners watch the screen while a team member drives it, and ask about how each pattern works.

## Product Purpose

A campus management console that demonstrates three design patterns working inside real tasks: enrolling students, changing course schedules, notifying students, and booking classrooms. Success means an examiner can see each pattern act at the moment it acts, and the team can answer "where is the pattern?" by pointing at the screen.

## Positioning

The patterns are not described beside the app; they are the app's behaviour made visible. A schedule change visibly fans out to observers, each notification shows which factory product carried it, and each booking shows which strategy judged it and why.

## Operating Context

- Run locally on a laptop, often projected or screen-shared in a classroom.
- Driven live by one presenter, demonstrating scenarios from the report: schedule change notifying enrolled students; Email, SMS and In-App notifications; regular (1–14 days), instructor (0–60 days) and special-event (7–90 days) bookings; capacity rejection; duplicate time-slot rejection.
- A `--demo` flag runs the same scenarios as console output.

## Capabilities and Constraints

- Domain: Student, Instructor, Course, Classroom; Observer (Course → Student), Simple Factory (NotificationFactory → Email/SMS/In-App), Strategy (BookingManager + three booking strategies).
- Notifications are simulated; nothing is really emailed or texted.
- Data is in memory and seeded with sample data on start; a reset restores it. No persistence, no accounts.
- Terminology: "enroll", "schedule", "notification preference", "booking strategy", "time slot".

## Brand Commitments

None. Report title: "Campus Management System — Software Design Patterns Project Report".

## Evidence on Hand

- `Campus_Management_System_Report.pdf`: team, supervisors, pattern descriptions and the test table.
- No real student data; sample data is invented and must look plainly like sample data.

## Product Principles

1. Show the pattern at the moment it acts, in the result of the action, not in a separate lecture panel.
2. Every rejection says which rule refused it.
3. A demo scenario takes at most two or three clicks.
4. The C++ code owns every rule; the page never re-implements logic.

## Accessibility & Inclusion

Readable when projected: generous type size and strong contrast.
