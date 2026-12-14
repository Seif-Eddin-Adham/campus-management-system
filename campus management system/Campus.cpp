#include "Campus.hpp"

#include "InstructorBookingStrategy.hpp"

using namespace std;

namespace {

struct CourseSeed {
    const char* code;
    const char* title;
    int capacity;
    const char* schedule;
    int instructor;
    vector<int> studentIDs;
};

}

Campus::Campus() {
    reset();
}

void Campus::reset() {
    // Courses point at students and instructors, so they go first.
    courses_.clear();
    students_.clear();
    instructors_.clear();
    classrooms_.clear();
    bookingManager_ = BookingManager();
    nextStudentID_ = 1001;

    instructors_.push_back(make_unique<Instructor>(1, "Dr. Hany Fawzy", "hany.fawzy@campus.example"));
    instructors_.push_back(make_unique<Instructor>(2, "Dr. Rania Saad", "rania.saad@campus.example"));

    addStudent("Mariam Adel", "mariam.adel@campus.example", NotificationType::Email);
    addStudent("Omar Khaled", "omar.khaled@campus.example", NotificationType::SMS);
    addStudent("Nour Hassan", "nour.hassan@campus.example", NotificationType::InApp);
    addStudent("Youssef Samir", "youssef.samir@campus.example", NotificationType::Email);
    addStudent("Salma Tarek", "salma.tarek@campus.example", NotificationType::SMS);
    addStudent("Karim Fathy", "karim.fathy@campus.example", NotificationType::InApp);

    classrooms_ = {
        Classroom("B-204", "Building B", 40),
        Classroom("A-310", "Building A", 60),
        Classroom("C-12", "Building C", 25),
        Classroom("Lab 3", "Engineering", 30),
        Classroom("Hall 2", "Main Hall", 150)
    };

    const vector<CourseSeed> seeds = {
        { "CS301", "Software Design Patterns", 30, "Sun 10:00", 0, { 1001, 1002, 1003, 1004 } },
        { "CS210", "Data Structures", 25, "Mon 09:00", 1, { 1002, 1005 } },
        { "MA201", "Discrete Mathematics", 40, "Tue 12:00", 1, { 1003, 1006 } },
        { "EE105", "Circuits I", 35, "Wed 14:00", 0, {} },
        { "CS499", "Senior Seminar", 2, "Thu 11:00", 0, { 1001, 1005 } }
    };

    for (const CourseSeed& seed : seeds) {
        auto course = make_unique<Course>(seed.code, seed.title, seed.capacity);
        course->setInstructor(instructors_[seed.instructor].get());
        course->setSchedule(seed.schedule); // nobody enrolled yet, so nobody is notified

        for (int id : seed.studentIDs) {
            course->enrollStudent(*findStudent(id));
        }

        courses_.push_back(move(course));
    }

    // One booking already on the books, made under the instructor rules.
    bookingManager_.setStrategy(make_unique<InstructorBookingStrategy>());
    bookingManager_.bookClassroom(*findClassroom("Lab 3"), 25, 3, "Wed 10:00");
}

Student& Campus::addStudent(const string& name, const string& email, NotificationType preference) {
    students_.push_back(make_unique<Student>(nextStudentID_++, name, email, preference));
    return *students_.back();
}

Student* Campus::findStudent(int id) {
    for (auto& student : students_) {
        if (student->getStudentID() == id) {
            return student.get();
        }
    }
    return nullptr;
}

Course* Campus::findCourse(const string& code) {
    for (auto& course : courses_) {
        if (course->getCourseCode() == code) {
            return course.get();
        }
    }
    return nullptr;
}

const Classroom* Campus::findClassroom(const string& roomNumber) const {
    for (const Classroom& classroom : classrooms_) {
        if (classroom.getRoomNumber() == roomNumber) {
            return &classroom;
        }
    }
    return nullptr;
}

const vector<unique_ptr<Student>>& Campus::getStudents() const {
    return students_;
}

const vector<unique_ptr<Course>>& Campus::getCourses() const {
    return courses_;
}

const vector<Classroom>& Campus::getClassrooms() const {
    return classrooms_;
}

BookingManager& Campus::getBookingManager() {
    return bookingManager_;
}
