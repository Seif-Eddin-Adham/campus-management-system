---
title: "Campus Management System"
subtitle: "Applying the Observer, Factory, Decorator and Strategy patterns in C++"
type: "Project Report"
short_title: "Campus Management System"
supervisors:
  - "Dr. Marwa Ahmed"
  - "Rahma Ali (Teaching Assistant)"
date: "December 2026"
version: "2.0"
members:
  - name: "Seif Eddin Adham"
    id: "192200119"
  - name: "Jad Sherif"
    id: "192200134"
  - name: "Seif Waleed"
    id: "192200015"
  - name: "Mohab Ahmed"
    id: "192200017"
  - name: "Fares ElSayed"
    id: "192200059"
toc: true
---

# Introduction

A university changes course schedules, reaches students through different channels and lets several kinds of
people book rooms under different rules. Written naively, each of these concerns turns into a growing chain of
`if` statements inside one class, and every new channel or rule means editing code that already works.

This project builds a small **Campus Management System in C++17** around four design patterns from the course
lectures. Each pattern answers one of the problems above:

| Problem | Pattern | Classes |
|:--|:--|:--|
| Students must hear about schedule changes automatically | Observer | `Course`, `Student` |
| Each student prefers Email, SMS or In-App messages | Simple Factory | `NotificationFactory` |
| A message may need extra behaviour (important, timestamped) | Decorator | `NotificationDecorator` |
| Students, instructors and events book rooms under different rules | Strategy | `BookingManager` |

: The problems the system solves and the pattern chosen for each.

The system runs two ways: a **console demo** (`--demo`) that executes the test scenarios of Section 6, and a
**local web interface** served by the same C++ program, which lets a user change schedules, enrol students and
book rooms while the patterns do the work behind the screen.

The code follows the conventions used in the lectures: `PascalCase` classes in matching `.hpp`/`.cpp` files,
`camelCase` methods, private members ending in `_` (such as `observers_`), interfaces with pure `virtual` methods
and a `virtual ~X() = default` destructor, and `override` on every implementation. Ownership uses
`std::unique_ptr`, so no object is deleted by hand.

# System Architecture

The program has three layers (Figure 1). The browser only draws what the server returns; every rule lives in C++.
The web layer translates HTTP requests into method calls on one `Campus` object, guarded by a mutex because the
server answers on several threads. `Campus` owns every student, instructor, course and room through
`std::unique_ptr`, which keeps the raw observer pointers held by each `Course` valid for the whole run.

![Layered architecture of the system.](figures/architecture.png){width=64%}

Figure 2 shows every class and how they relate. The pattern diagrams in Section 3 show the members of each part.

![Class diagram of the whole system (members omitted; see the pattern diagrams).](figures/uml-class-full.png){width=88%}

# Design Patterns

## Observer: schedule changes

**Intent.** Define a one-to-many dependency so that when one object changes state, all its dependents are
notified and updated automatically [1].

`Course` is the concrete subject and `Student` the concrete observer (Figure 3). Enrolling a student calls
`registerObserver(&student)`; unenrolling calls `removeObserver`, so no stale pointer is kept. When
`setSchedule` actually changes the time, the course calls `notifyObservers()`, which calls `update()` on every
registered student. The course never knows how a student is contacted; it only knows the `CourseObserver`
interface. A schedule that does not change notifies nobody.

![Observer pattern: Course is the subject, Student the observer.](figures/uml-observer.png){width=55%}

## Simple Factory: notification channels

**Intent.** Put the decision of which concrete class to create in one place, so clients depend only on the
product interface [1].

Inside `update()`, a student asks `NotificationFactory::createNotification(preference)` for a channel and gets
back a `std::unique_ptr<Notification>` (Figure 4). Each channel picks its own recipient: Email uses the
address, SMS the student ID and In-App the name. Adding a channel means one new class and one new `case` in the
factory; `Student` and `Course` stay untouched.

![Simple Factory: NotificationFactory creates the channel the student prefers.](figures/uml-factory.png){width=64%}

## Decorator: important and timestamped messages

**Intent.** Attach additional responsibilities to an object dynamically, as a flexible alternative to
subclassing [1].

`NotificationDecorator` *is a* `Notification` and *has a* `Notification` it forwards to (Figure 5).
`ImportantNotificationDecorator` adds the prefix `[IMPORTANT]` and `TimestampNotificationDecorator` appends the
send time. Because decorators stack, a schedule change is sent as `Important(Timestamp(channel))` without a
class for every combination, which avoids the "class explosion" the lectures warn about.

![Decorator: concrete decorators wrap any channel and stack freely.](figures/uml-decorator.png){width=66%}

## Strategy: room booking rules

**Intent.** Define a family of algorithms, encapsulate each one, and make them interchangeable [1].

`BookingManager` is the context; it holds one `std::unique_ptr<BookingStrategy>` that can be swapped at run time
with `setStrategy` (Figure 6). Each concrete strategy owns its own advance-booking window, while the shared
capacity rule lives once in the protected `checkCapacity` helper. The manager adds the rule every booking
shares: one reservation per room and time slot. A new kind of booking is one new class; nothing existing changes.

| Strategy | Days in advance | Example user |
|:--|:-:|:--|
| `RegularBookingStrategy` | 1 to 14 | Student group |
| `InstructorBookingStrategy` | 0 to 60 | Lecturer |
| `SpecialEventBookingStrategy` | 7 to 90 | Conference, ceremony |

: The three booking strategies. All of them also require the room to fit the attendees.

![Strategy: BookingManager delegates the decision to the chosen strategy.](figures/uml-strategy.png){width=70%}

# Dynamic Behaviour

Figure 7 (left) follows one schedule change from the browser to every inbox. It shows the three notification
patterns working together: Observer decides *who* is told, the Factory decides *which channel*, and the
Decorators decide *what the message looks like*. Figure 7 (right) follows a booking request: the web layer turns
the strategy name from the form into a strategy object and hands it to the manager, which checks for a double
booking and then lets the strategy decide.

![Sequence diagrams: changing a course's schedule (left) and booking a classroom (right).](figures/uml-sequences.png){width=100%}

# Web Interface

The interface has three tabs. The **Week** tab (Figure 8) shows the timetable. Changing CS301 from Sunday 10:00
to Monday 12:00 lists the four students who were notified and the channel each received (Observer and Factory).
The booking panel shows a Special event request rejected by its strategy for being only three days ahead.

![Week tab after a schedule change and a rejected booking.](figures/ui-week.png){width=54%}

The **Courses** tab (Figure 9, left) lists enrolments and lets a user enrol or remove a student, which registers
or removes an observer; CS499 shows as full. The **Students** tab (right) shows each student's inbox: Mariam's
e-mail carries both decorations, the `[IMPORTANT]` prefix and the `Sent at` time.

![Courses tab (left) and Students tab with the decorated notification (right).](figures/ui-courses-students.png){width=94%}

# Testing

The console demo (`campus.exe --demo`) runs scenarios 1 to 7 on fresh objects; scenario 8 runs through the web
interface on the sample data. The cases were also repeated through the web API, including invalid input (a
non-numeric ID returns HTTP 400 with a clear message).

| # | Scenario | Expected | Result |
|:-:|:--|:--|:-:|
| 1 | Two students enrolled, schedule changed | Both notified, each by their own channel | Pass |
| 2 | Email, SMS and In-App students enrolled | Address, student ID and name used as recipients | Pass |
| 3 | Same message sent plain and decorated | Decorated copy has `[IMPORTANT]` and `Sent at` | Pass |
| 4 | Student unenrolled, schedule changed | Removed student receives nothing | Pass |
| 5 | Regular 5 days, Instructor same day, Event 10 days | All three approved by their strategy | Pass |
| 6 | 45 attendees in a 40-seat room | Rejected by the capacity rule | Pass |
| 7 | Same room and slot booked twice | Second booking rejected as a duplicate | Pass |
| 8 | Seminar at capacity (2 of 2), one more enrolment | Rejected, course full | Pass |

: Test scenarios and results.

# Conclusion

The four patterns keep each kind of change in one place. A new notification channel, a new message decoration or
a new booking rule is a new class rather than an edit to `Course`, `Student` or `BookingManager`, which is the
Open-Closed Principle the lectures stress. Depending on interfaces (`CourseObserver`, `Notification`,
`BookingStrategy`) rather than concrete classes is what lets the web interface and the console demo reuse the
same domain code unchanged.

Possible extensions are saving data to a file or database, real e-mail and SMS delivery behind the existing
channel classes, and a Factory Method variant in which each faculty decides its default channel.

# References

1. E. Gamma, R. Helm, R. Johnson and J. Vlissides, *Design Patterns: Elements of Reusable Object-Oriented
   Software*. Addison-Wesley, 1994.
2. E. Freeman and E. Robson, *Head First Design Patterns*, 2nd ed. O'Reilly Media, 2020.
3. Software Design Patterns course lectures 2 to 6 (Design Patterns, Observer, Decorator parts 1 and 2,
   Factory), 2026.
4. Y. Hirose, *cpp-httplib*, version 0.18.3. https://github.com/yhirose/cpp-httplib
