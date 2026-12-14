#include "Student.hpp"

#include <iostream>
#include <memory>

#include "ImportantNotificationDecorator.hpp"
#include "NotificationFactory.hpp"
#include "TimestampNotificationDecorator.hpp"

using namespace std;

Student::Student(int id, const string& name, const string& email,
                 NotificationType preference)
    : studentID_(id), name_(name), email_(email), notificationPreference_(preference) {
}

int Student::getStudentID() const {
    return studentID_;
}

string Student::getName() const {
    return name_;
}

string Student::getEmail() const {
    return email_;
}

NotificationType Student::getNotificationPreference() const {
    return notificationPreference_;
}

void Student::setNotificationPreference(NotificationType preference) {
    notificationPreference_ = preference;
}

const vector<Delivery>& Student::getInbox() const {
    return inbox_;
}

void Student::displayInfo() const {
    cout << "Name: " << name_ << '\n';
    cout << "Student ID: " << studentID_ << '\n';
    cout << "Email: " << email_ << '\n';
}

void Student::update(const string& courseCode,
                     const string& courseTitle,
                     const string& newSchedule) {
    // The factory picks the channel; the channel picks the recipient address.
    unique_ptr<Notification> notification =
        NotificationFactory::createNotification(notificationPreference_);

    // The decorators wrap the channel: a schedule change is important and timestamped.
    notification = make_unique<TimestampNotificationDecorator>(move(notification));
    notification = make_unique<ImportantNotificationDecorator>(move(notification));

    string message = "The schedule of course " + courseCode + " - " + courseTitle +
                          " has been updated. New Schedule: " + newSchedule;

    inbox_.push_back(notification->send({ studentID_, name_, email_ }, message));
}
