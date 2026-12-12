#include <iostream>

#include "student.h"
#include "instructor.h"
#include "course.h"
#include "classroom.h"

#include "BookingStrategy.h"
#include "RegularBookingStrategy.h"
#include "InstructorBookingStrategy.h"
#include "SpecialEventBookingStrategy.h"
#include "BookingManager.h"

int main()
{

    RegularBookingStrategy regularStrategy;

    BookingManager bookingManager;

    bookingManager.setStrategy(&regularStrategy);

    std::cout << "\n========== CLASSROOM RESERVATION ==========\n";

    // First reservation
    std::cout << "\n[BOOKING REQUEST]\n";
    std::cout << "Classroom: A205\n";
    std::cout << "Time: Wednesday - 02:00 PM\n";
    std::cout << "Student: Ahmed Ali\n";
    // Create classroom
    Classroom classroom1(
        "A205",
        "Engineering Building",
        10
    );
    // ========================================
    // FINAL CLASSROOM RESERVATION DEMONSTRATION
    // ========================================

    bookingManager.bookClassroom(
        classroom1,
        20,
        5,
        "Wednesday - 02:00 PM"
    );

    // Second reservation: same classroom and time
    std::cout << "\n[BOOKING REQUEST]\n";
    std::cout << "Classroom: A205\n";
    std::cout << "Time: Wednesday - 02:00 PM\n";
    std::cout << "Student: Omar Hassan\n";

    bookingManager.bookClassroom(
        classroom1,
        15,
        5,
        "Wednesday - 02:00 PM"
    );

    std::cout << "\n========================================\n";
    std::cout << "    DEMONSTRATION COMPLETED\n";
    std::cout << "========================================\n";

}

