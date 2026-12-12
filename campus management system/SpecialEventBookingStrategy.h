#pragma once

#include "BookingStrategy.h"

class SpecialEventBookingStrategy : public BookingStrategy
{
public:
    bool book(
        const Classroom& classroom,
        int attendees,
        int daysInAdvance
    ) const override;

};