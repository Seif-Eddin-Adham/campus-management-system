#pragma once

#include "BookingStrategy.h"
#include <string>
#include <vector>

class BookingManager
{
private:
    BookingStrategy* strategy;

    struct Reservation
    {
        std::string roomNumber;
        std::string timeSlot;
    };

    std::vector<Reservation> reservations;

public:
    BookingManager();

    void setStrategy(BookingStrategy* newStrategy);

    bool bookClassroom(
        const Classroom& classroom,
        int attendees,
        int daysInAdvance,
        const std::string& timeSlot
    );
};
