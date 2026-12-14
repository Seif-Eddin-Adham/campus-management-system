#pragma once

#include "BookingStrategy.hpp"

// Concrete strategy: instructor bookings, 0 to 60 days ahead.
class InstructorBookingStrategy : public BookingStrategy {
public:
    BookingDecision book(const Classroom& classroom, int attendees, int daysInAdvance) const override;
    std::string name() const override;
};
