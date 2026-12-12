#include "InstructorBookingStrategy.h"

#include <iostream>

bool InstructorBookingStrategy::book(
    const Classroom& classroom,
    int attendees,
    int daysInAdvance) const
{
    std::cout << "\n[INSTRUCTOR BOOKING]\n";

    if (daysInAdvance < 0 || daysInAdvance > 60)
    {
        std::cout << "Booking rejected!\n";
        std::cout << "Instructors can book between 0 and 60 days in advance.\n";
        return false;
    }

    if (attendees <= 0 || attendees > classroom.getCapacity())
    {
        std::cout << "Booking rejected!\n";
        std::cout << "Invalid number of attendees or insufficient capacity.\n";
        return false;
    }

    std::cout << "Booking approved!\n";
    std::cout << "Room: " << classroom.getRoomNumber() << '\n';
    std::cout << "Attendees: " << attendees << '\n';

    return true;
}
