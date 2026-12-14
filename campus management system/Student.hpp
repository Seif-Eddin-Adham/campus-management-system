#pragma once

#include <string>
#include <vector>

#include "CourseObserver.hpp"
#include "Notification.hpp"

// Concrete observer: a student is told whenever an enrolled course changes its schedule.
class Student : public CourseObserver {
public:
    Student(int id, const std::string& name, const std::string& email,
            NotificationType preference = NotificationType::InApp);

    int getStudentID() const;
    std::string getName() const;
    std::string getEmail() const;

    NotificationType getNotificationPreference() const;
    void setNotificationPreference(NotificationType preference);

    // Every notification this student has received, oldest first.
    const std::vector<Delivery>& getInbox() const;

    void displayInfo() const;

    void update(const std::string& courseCode,
                const std::string& courseTitle,
                const std::string& newSchedule) override;

private:
    int studentID_;
    std::string name_;
    std::string email_;
    NotificationType notificationPreference_;
    std::vector<Delivery> inbox_;
};
