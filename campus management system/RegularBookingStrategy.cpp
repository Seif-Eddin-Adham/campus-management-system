#include "RegularBookingStrategy.h"

#include <iostream>

bool RegularBookingStrategy::book(
    const Classroom& classroom,
    int attendees,
    int daysInAdvance) const
{
    std::cout << "\n[REGULAR STUDENT BOOKING]\n";

    if (daysInAdvance < 1 || daysInAdvance > 14)
    {
        std::cout << "Booking rejected!\n";
        std::cout << "Students must book between 1 and 14 days in advance.\n";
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
