#include "Course.hpp"

#include <algorithm>
#include <iostream>

using namespace std;

Course::Course(const string& courseCode, const string& title, int maxStudents)
    : courseCode_(courseCode),
      title_(title),
      schedule_("Not scheduled"),
      maxStudents_(maxStudents),
      instructor_(nullptr) {
}

void Course::setInstructor(Instructor* instructor) {
    instructor_ = instructor;
}

bool Course::setSchedule(const string& schedule) {
    if (schedule_ == schedule) {
        return false;
    }

    previousSchedule_ = schedule_;
    schedule_ = schedule;

    notifyObservers();
    return true;
}

EnrollResult Course::enrollStudent(Student& student) {
    for (Student* enrolled : enrolledStudents_) {
        if (enrolled->getStudentID() == student.getStudentID()) {
            return EnrollResult::AlreadyEnrolled;
        }
    }

    if (static_cast<int>(enrolledStudents_.size()) >= maxStudents_) {
        return EnrollResult::CourseFull;
    }

    enrolledStudents_.push_back(&student);

    // Enrolling subscribes the student to schedule changes.
    registerObserver(&student);

    return EnrollResult::Enrolled;
}

bool Course::unenrollStudent(int studentID) {
    auto found = find_if(enrolledStudents_.begin(), enrolledStudents_.end(),
                              [studentID](const Student* s) { return s->getStudentID() == studentID; });

    if (found == enrolledStudents_.end()) {
        return false;
    }

    // Leaving the course unsubscribes the student, so no stale pointer is kept.
    removeObserver(*found);
    enrolledStudents_.erase(found);
    return true;
}

void Course::registerObserver(CourseObserver* o) {
    if (o == nullptr) {
        return;
    }

    if (find(observers_.begin(), observers_.end(), o) == observers_.end()) {
        observers_.push_back(o);
    }
}

void Course::removeObserver(CourseObserver* o) {
    observers_.erase(remove(observers_.begin(), observers_.end(), o), observers_.end());
}

void Course::notifyObservers() {
    for (CourseObserver* observer : observers_) {
        observer->update(courseCode_, title_, schedule_);
    }
}

string Course::getCourseCode() const {
    return courseCode_;
}

string Course::getTitle() const {
    return title_;
}

string Course::getSchedule() const {
    return schedule_;
}

string Course::getPreviousSchedule() const {
    return previousSchedule_;
}

int Course::getMaxStudents() const {
    return maxStudents_;
}

const Instructor* Course::getInstructor() const {
    return instructor_;
}

const vector<Student*>& Course::getEnrolledStudents() const {
    return enrolledStudents_;
}

void Course::displayInfo() const {
    cout << "\n========== COURSE INFORMATION ==========\n";
    cout << "Course Code: " << courseCode_ << '\n';
    cout << "Course Title: " << title_ << '\n';
    cout << "Schedule: " << schedule_ << '\n';
    cout << "Instructor: " << (instructor_ ? instructor_->getName() : "Not assigned") << '\n';
    cout << "Enrolled Students: " << enrolledStudents_.size() << "/" << maxStudents_ << '\n';
    cout << "========================================\n";
}
