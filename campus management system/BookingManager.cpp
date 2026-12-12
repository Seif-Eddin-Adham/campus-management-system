
#include "BookingManager.h"

#include <iostream>

BookingManager::BookingManager()
{
    strategy = nullptr;
}

void BookingManager::setStrategy(BookingStrategy* newStrategy)
{
    strategy = newStrategy;
}

bool BookingManager::bookClassroom(
    const Classroom& classroom,
    int attendees,
    int daysInAdvance,
    const std::string& timeSlot)
{
    if (strategy == nullptr)
    {
        std::cout << "Error: No booking strategy selected!\n";
        return false;
    }

    
    for (const Reservation& reservation : reservations)
    {
        if (reservation.roomNumber == classroom.getRoomNumber() &&
            reservation.timeSlot == timeSlot)
        {
            std::cout << "\n[FAILED] Classroom is already reserved "
                << "for this time slot!\n";

            return false;
        }
    }

    bool approved = strategy->book(
        classroom,
        attendees,
        daysInAdvance
    );

    if (approved)
    {
        reservations.push_back({
            classroom.getRoomNumber(),
            timeSlot
            });

        std::cout << "[SUCCESS] Classroom reserved successfully!\n";
    }

    return approved;
}

