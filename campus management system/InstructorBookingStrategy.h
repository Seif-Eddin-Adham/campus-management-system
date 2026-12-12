#pragma once

#include "BookingStrategy.h"

class InstructorBookingStrategy : public BookingStrategy
{
public:
    bool book(
        const Classroom& classroom,
        int attendees,
        int daysInAdvance
    ) const override;
};
