#pragma once

#include <string>
#include "CourseObserver.h"
#include "Notification.h"

class Student : public CourseObserver
{
private:
    int studentID;
    std::string name;
    std::string email;
    NotificationType notificationPreference;

public:
    Student(int id,
        const std::string& studentName,
        const std::string& studentEmail,
        NotificationType preference = NotificationType::InApp);

    int getStudentID() const;
    std::string getName() const;
    std::string getEmail() const;

    void displayInfo() const;

    // Observer Pattern
    void update(
        const std::string& courseCode,
        const std::string& courseTitle,
        const std::string& newSchedule
    ) override;
};

