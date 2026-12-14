#include "RegularBookingStrategy.hpp"

using namespace std;

BookingDecision RegularBookingStrategy::book(const Classroom& classroom, int attendees, int daysInAdvance) const {
    if (daysInAdvance < 1 || daysInAdvance > 14) {
        return { false, "Students must book 1 to 14 days in advance." };
    }

    BookingDecision capacity = checkCapacity(classroom, attendees);
    if (!capacity.approved) {
        return capacity;
    }

    return { true, "Within the Regular rules: 1 to 14 days ahead, room fits " +
                   to_string(attendees) + " of " + to_string(classroom.getCapacity()) + "." };
}

string RegularBookingStrategy::name() const {
    return "Regular";
}
