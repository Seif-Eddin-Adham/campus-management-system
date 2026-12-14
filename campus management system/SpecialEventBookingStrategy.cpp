#include "SpecialEventBookingStrategy.hpp"

using namespace std;

BookingDecision SpecialEventBookingStrategy::book(const Classroom& classroom, int attendees, int daysInAdvance) const {
    if (daysInAdvance < 7 || daysInAdvance > 90) {
        return { false, "Special events need 7 to 90 days of advance booking." };
    }

    BookingDecision capacity = checkCapacity(classroom, attendees);
    if (!capacity.approved) {
        return capacity;
    }

    return { true, "Within the Special event rules: 7 to 90 days ahead, room fits " +
                   to_string(attendees) + " of " + to_string(classroom.getCapacity()) + "." };
}

string SpecialEventBookingStrategy::name() const {
    return "Special event";
}
