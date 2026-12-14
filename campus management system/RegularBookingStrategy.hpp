#pragma once

#include "BookingStrategy.hpp"

// Concrete strategy: student bookings, 1 to 14 days ahead.
class RegularBookingStrategy : public BookingStrategy {
public:
    BookingDecision book(const Classroom& classroom, int attendees, int daysInAdvance) const override;
    std::string name() const override;
};
