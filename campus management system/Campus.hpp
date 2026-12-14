#pragma once

#include <memory>
#include <string>
#include <vector>

#include "BookingManager.hpp"
#include "Classroom.hpp"
#include "Course.hpp"
#include "Instructor.hpp"
#include "Student.hpp"

// Owns every object of the running system. Students and instructors are held
// by unique_ptr so the raw pointers that courses keep to them stay valid.
class Campus {
public:
    Campus();

    // Replaces everything with the sample data.
    void reset();

    Student& addStudent(const std::string& name, const std::string& email, NotificationType preference);

    Student* findStudent(int id);
    Course* findCourse(const std::string& code);
    const Classroom* findClassroom(const std::string& roomNumber) const;

    const std::vector<std::unique_ptr<Student>>& getStudents() const;
    const std::vector<std::unique_ptr<Course>>& getCourses() const;
    const std::vector<Classroom>& getClassrooms() const;
    BookingManager& getBookingManager();

private:
    std::vector<std::unique_ptr<Instructor>> instructors_;
    std::vector<std::unique_ptr<Student>> students_;
    std::vector<std::unique_ptr<Course>> courses_;
    std::vector<Classroom> classrooms_;
    BookingManager bookingManager_;
    int nextStudentID_ = 1001;
};
