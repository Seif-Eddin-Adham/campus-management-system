#pragma once

#include <string>
#include <vector>

#include "CourseSubject.hpp"
#include "Instructor.hpp"
#include "Student.hpp"

enum class EnrollResult {
    Enrolled,
    AlreadyEnrolled,
    CourseFull
};

// Concrete subject: notifies its enrolled students when the schedule changes.
// The course does not own its students or instructor. Whoever creates them
// must keep them alive for as long as the course exists.
class Course : public CourseSubject {
public:
    Course(const std::string& courseCode, const std::string& title, int maxStudents);

    void setInstructor(Instructor* instructor);

    // Returns false when the schedule did not change (nobody is notified).
    bool setSchedule(const std::string& schedule);

    EnrollResult enrollStudent(Student& student);
    bool unenrollStudent(int studentID);

    void registerObserver(CourseObserver* o) override;
    void removeObserver(CourseObserver* o) override;
    void notifyObservers() override;

    std::string getCourseCode() const;
    std::string getTitle() const;
    std::string getSchedule() const;
    std::string getPreviousSchedule() const;
    int getMaxStudents() const;
    const Instructor* getInstructor() const;
    const std::vector<Student*>& getEnrolledStudents() const;

    void displayInfo() const;

private:
    std::string courseCode_;
    std::string title_;
    std::string schedule_;
    std::string previousSchedule_;
    int maxStudents_;
    Instructor* instructor_;
    std::vector<Student*> enrolledStudents_;
    std::vector<CourseObserver*> observers_;
};
