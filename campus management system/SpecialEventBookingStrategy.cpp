#include "SpecialEventBookingStrategy.h"

#include <iostream>

bool SpecialEventBookingStrategy::book(
    const Classroom& classroom,
    int attendees,
    int daysInAdvance) const
{
    std::cout << "\n[SPECIAL EVENT BOOKING]\n";

    if (daysInAdvance < 7 || daysInAdvance > 90)
    {
        std::cout << "Booking rejected!\n";
        std::cout << "Special events require 7 to 90 days of advance booking.\n";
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
