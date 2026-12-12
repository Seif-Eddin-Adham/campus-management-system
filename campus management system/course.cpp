#include "Course.h"
#include <iostream>
#include <algorithm>

Course::Course(const std::string& code,
    const std::string& courseTitle,
    int capacity)
{
    courseCode = code;
    title = courseTitle;
    maxStudents = capacity;

    instructor = nullptr;
    schedule = "Not scheduled";
}

void Course::setInstructor(Instructor* courseInstructor)
{
    instructor = courseInstructor;
}

void Course::setSchedule(const std::string& newSchedule)
{
    if (schedule == newSchedule)
    {
        return;
    }

    schedule = newSchedule;

    // Notify all registered observers
    notifyObservers();
}

bool Course::enrollStudent(Student& student)
{
    // Check whether the student is already enrolled
    for (Student* enrolled : enrolledStudents)
    {
        if (enrolled->getStudentID() == student.getStudentID())
        {
            std::cout << "Student is already enrolled!\n";
            return false;
        }
    }

    // Check course capacity
    if (enrolledStudents.size() >= maxStudents)
    {
        std::cout << "Course is full!\n";
        return false;
    }

    enrolledStudents.push_back(&student);

    // Automatically register student as an observer
    attachObserver(&student);

    std::cout << student.getName()
        << " successfully enrolled in "
        << title << "!\n";

    return true;
}

// Register an observer
void Course::attachObserver(CourseObserver* observer)
{
    if (observer == nullptr)
    {
        return;
    }

    if (std::find(observers.begin(), observers.end(), observer)
        == observers.end())
    {
        observers.push_back(observer);
    }
}

// Remove an observer
void Course::detachObserver(CourseObserver* observer)
{
    observers.erase(
        std::remove(observers.begin(), observers.end(), observer),
        observers.end()
    );
}

// Notify all observers
void Course::notifyObservers()
{
    for (CourseObserver* observer : observers)
    {
        observer->update(courseCode, title, schedule);
    }
}

std::string Course::getCourseCode() const
{
    return courseCode;
}

std::string Course::getTitle() const
{
    return title;
}

std::string Course::getSchedule() const
{
    return schedule;
}

void Course::displayInfo() const
{
    std::cout << "\n========== COURSE INFORMATION ==========\n";

    std::cout << "Course Code: " << courseCode << '\n';
    std::cout << "Course Title: " << title << '\n';
    std::cout << "Schedule: " << schedule << '\n';

    if (instructor != nullptr)
    {
        std::cout << "Instructor: " << instructor->getName() << '\n';
    }
    else
    {
        std::cout << "Instructor: Not assigned\n";
    }

    std::cout << "Enrolled Students: "
        << enrolledStudents.size() << "/"
        << maxStudents << '\n';

    std::cout << "========================================\n";
}
