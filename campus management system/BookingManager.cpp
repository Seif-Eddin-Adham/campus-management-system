#include "BookingManager.hpp"

using namespace std;

void BookingManager::setStrategy(unique_ptr<BookingStrategy> strategy) {
    strategy_ = move(strategy);
}

BookingResult BookingManager::bookClassroom(const Classroom& classroom, int attendees, int daysInAdvance,
                                            const string& timeSlot) {
    if (!strategy_) {
        return { false, "None", "No booking strategy selected." };
    }

    for (const Reservation& reservation : reservations_) {
        if (reservation.roomNumber == classroom.getRoomNumber() && reservation.timeSlot == timeSlot) {
            return { false, strategy_->name(),
                     "Room " + classroom.getRoomNumber() + " is already reserved for " + timeSlot + "." };
        }
    }

    BookingDecision decision = strategy_->book(classroom, attendees, daysInAdvance);

    if (decision.approved) {
        reservations_.push_back({ classroom.getRoomNumber(), timeSlot, strategy_->name(), attendees });
    }

    return { decision.approved, strategy_->name(), decision.reason };
}

const vector<Reservation>& BookingManager::getReservations() const {
    return reservations_;
}
