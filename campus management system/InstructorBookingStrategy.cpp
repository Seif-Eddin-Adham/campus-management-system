#include "InstructorBookingStrategy.hpp"

using namespace std;

BookingDecision InstructorBookingStrategy::book(const Classroom& classroom, int attendees, int daysInAdvance) const {
    if (daysInAdvance < 0 || daysInAdvance > 60) {
        return { false, "Instructors can book 0 to 60 days in advance." };
    }

    BookingDecision capacity = checkCapacity(classroom, attendees);
    if (!capacity.approved) {
        return capacity;
    }

    return { true, "Within the Instructor rules: 0 to 60 days ahead, room fits " +
                   to_string(attendees) + " of " + to_string(classroom.getCapacity()) + "." };
}

string InstructorBookingStrategy::name() const {
    return "Instructor";
}
