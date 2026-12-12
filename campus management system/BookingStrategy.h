#pragma once

#include "classroom.h"

class BookingStrategy
{
public:
    virtual bool book(
        const Classroom& classroom,
        int attendees,
        int daysInAdvance
    ) const = 0;

    virtual ~BookingStrategy() = default;
};
