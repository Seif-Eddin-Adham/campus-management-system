
#pragma once

#include <string>
#include <vector>

#include "Student.h"
#include "Instructor.h"
#include "CourseSubject.h"

class Course : public CourseSubject
{
private:
    std::string courseCode;
    std::string title;
    std::string schedule;

    int maxStudents;

    Instructor* instructor;

    std::vector<Student*> enrolledStudents;

    // Observer Pattern
    std::vector<CourseObserver*> observers;

public:
    Course(const std::string& code,
        const std::string& courseTitle,
        int capacity);

    void setInstructor(Instructor* courseInstructor);
    void setSchedule(const std::string& newSchedule);

    bool enrollStudent(Student& student);

    // Subject Pattern Operations
    void attachObserver(CourseObserver* observer) override;
    void detachObserver(CourseObserver* observer) override;
    void notifyObservers() override;

    std::string getCourseCode() const;
    std::string getTitle() const;
    std::string getSchedule() const;

    void displayInfo() const;
};
