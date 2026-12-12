
#include "Student.h"
#include <iostream>
#include "NotificationFactory.h"
#include <memory>
#include <string>

Student::Student(int id,
    const std::string& studentName,
    const std::string& studentEmail,
    NotificationType preference)
{
    studentID = id;
    name = studentName;
    email = studentEmail;
    notificationPreference = preference;
}

int Student::getStudentID() const
{
    return studentID;
}

std::string Student::getName() const
{
    return name;
}

std::string Student::getEmail() const
{
    return email;
}

void Student::displayInfo() const
{
    std::cout << "Name: " << name << '\n';
    std::cout << "Student ID: " << studentID << '\n';
    std::cout << "Email: " << email << '\n';
}



void Student::update(
    const std::string& courseCode,
    const std::string& courseTitle,
    const std::string& newSchedule)
{
    // Create the appropriate notification using Factory
    std::unique_ptr<Notification> notification =
        NotificationFactory::createNotification(notificationPreference);

    // Determine the notification recipient
    std::string recipient;

    switch (notificationPreference)
    {
    case NotificationType::Email:
        recipient = email;
        break;

    case NotificationType::SMS:
        recipient = "Student ID: " + std::to_string(studentID);
        break;

    case NotificationType::InApp:
        recipient = name;
        break;
    }

    // Prepare the notification message
    std::string message =
        "The schedule of course " +
        courseCode + " - " +
        courseTitle +
        " has been updated. New Schedule: " +
        newSchedule;

    // Send the notification
    notification->send(recipient, message);
}

