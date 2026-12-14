#include "ConsoleDemo.hpp"

#include <iostream>
#include <memory>

#include "Student.hpp"
#include "Instructor.hpp"
#include "Course.hpp"
#include "Classroom.hpp"
#include "BookingManager.hpp"
#include "NotificationFactory.hpp"
#include "ImportantNotificationDecorator.hpp"
#include "TimestampNotificationDecorator.hpp"
#include "RegularBookingStrategy.hpp"
#include "InstructorBookingStrategy.hpp"
#include "SpecialEventBookingStrategy.hpp"

using namespace std;

static void printHeading(const string& title) {
    cout << "\n========== " << title << " ==========\n";
}

static void printDelivery(const Delivery& delivery) {
    cout << "[" << delivery.channel << "] to " << delivery.recipient << '\n' << "  ";
    for (char c : delivery.message) {
        cout << c;
        if (c == '\n') {
            cout << "  "; // keep every line of a multi-line message indented
        }
    }
    cout << '\n';
}

static void printLatestNotification(const Student& student) {
    printDelivery(student.getInbox().back());
}

static void printBooking(const string& label, const BookingResult& result) {
    cout << label << " -> " << (result.approved ? "APPROVED" : "REJECTED")
         << " (" << result.strategyName << "): " << result.reason << '\n';
}

void runConsoleDemo() {
    Instructor instructor(1, "Dr. Hany Fawzy", "hany.fawzy@campus.example");

    Student mariam(1001, "Mariam Adel", "mariam.adel@campus.example", NotificationType::Email);
    Student omar(1002, "Omar Khaled", "omar.khaled@campus.example", NotificationType::SMS);
    Student nour(1003, "Nour Hassan", "nour.hassan@campus.example", NotificationType::InApp);

    Course course("CS301", "Software Design Patterns", 30);
    course.setInstructor(&instructor);
    course.setSchedule("Sun 10:00");

    printHeading("OBSERVER: schedule change notifies enrolled students");
    course.enrollStudent(mariam);
    course.enrollStudent(omar);
    course.setSchedule("Mon 12:00");
    cout << "Two students enrolled; both were notified:\n";
    printLatestNotification(mariam);
    printLatestNotification(omar);

    printHeading("FACTORY: Email, SMS and In-App notifications");
    course.enrollStudent(nour);
    course.setSchedule("Tue 09:00");
    printLatestNotification(mariam);
    printLatestNotification(omar);
    printLatestNotification(nour);

    printHeading("DECORATOR: the same notification, plain and decorated");
    Contact contact{ 1001, "Mariam Adel", "mariam.adel@campus.example" };
    unique_ptr<Notification> plain = NotificationFactory::createNotification(NotificationType::Email);
    printDelivery(plain->send(contact, "Room B-204 is open for study today."));

    unique_ptr<Notification> decorated = make_unique<ImportantNotificationDecorator>(
        make_unique<TimestampNotificationDecorator>(
            NotificationFactory::createNotification(NotificationType::Email)));
    printDelivery(decorated->send(contact, "Room B-204 is open for study today."));

    printHeading("UNENROLL: detached students are no longer notified");
    course.unenrollStudent(omar.getStudentID());
    size_t omarInboxBefore = omar.getInbox().size();
    course.setSchedule("Wed 11:00");
    cout << "Omar's inbox grew by " << omar.getInbox().size() - omarInboxBefore << " notifications.\n";

    printHeading("STRATEGY: classroom booking rules");
    Classroom room("B-204", "Building B", 40);
    BookingManager manager;

    manager.setStrategy(make_unique<RegularBookingStrategy>());
    printBooking("Regular, 20 attendees, 5 days ahead", manager.bookClassroom(room, 20, 5, "Sun 10:00"));

    manager.setStrategy(make_unique<InstructorBookingStrategy>());
    printBooking("Instructor, 35 attendees, same day", manager.bookClassroom(room, 35, 0, "Mon 10:00"));

    manager.setStrategy(make_unique<SpecialEventBookingStrategy>());
    printBooking("Special event, 40 attendees, 10 days ahead", manager.bookClassroom(room, 40, 10, "Tue 10:00"));

    printHeading("CAPACITY CHECK");
    manager.setStrategy(make_unique<RegularBookingStrategy>());
    printBooking("Regular, 45 attendees in a 40-seat room", manager.bookClassroom(room, 45, 5, "Wed 10:00"));

    printHeading("DUPLICATE BOOKING");
    printBooking("First booking for Thu 10:00", manager.bookClassroom(room, 10, 3, "Thu 10:00"));
    printBooking("Same room, same slot again", manager.bookClassroom(room, 10, 3, "Thu 10:00"));
}
