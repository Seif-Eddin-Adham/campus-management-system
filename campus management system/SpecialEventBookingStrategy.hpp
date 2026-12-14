#pragma once

#include "BookingStrategy.hpp"

// Concrete strategy: special event bookings, 7 to 90 days ahead.
class SpecialEventBookingStrategy : public BookingStrategy {
public:
    BookingDecision book(const Classroom& classroom, int attendees, int daysInAdvance) const override;
    std::string name() const override;
};
