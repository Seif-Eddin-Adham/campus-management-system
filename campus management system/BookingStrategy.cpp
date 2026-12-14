#include "BookingStrategy.hpp"

using namespace std;

BookingDecision BookingStrategy::checkCapacity(const Classroom& classroom, int attendees) {
    if (attendees <= 0) {
        return { false, "At least 1 attendee is needed." };
    }

    if (attendees > classroom.getCapacity()) {
        return { false, "Room " + classroom.getRoomNumber() + " holds " +
                        to_string(classroom.getCapacity()) + " people; " +
                        to_string(attendees) + " were requested." };
    }

    return { true, "" };
}
