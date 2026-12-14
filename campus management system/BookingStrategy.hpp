#pragma once

#include <string>

#include "Classroom.hpp"

// The verdict a booking strategy gives, with the rule that decided it.
struct BookingDecision {
    bool approved;
    std::string reason;
};

// Strategy interface: each kind of booking brings its own rules.
class BookingStrategy {
public:
    virtual BookingDecision book(const Classroom& classroom, int attendees, int daysInAdvance) const = 0;
    virtual std::string name() const = 0;
    virtual ~BookingStrategy() = default;

protected:
    // Rule shared by every strategy: the room must fit the attendees.
    static BookingDecision checkCapacity(const Classroom& classroom, int attendees);
};
