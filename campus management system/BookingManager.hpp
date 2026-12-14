#pragma once

#include <memory>
#include <string>
#include <vector>

#include "BookingStrategy.hpp"

struct Reservation {
    std::string roomNumber;
    std::string timeSlot;
    std::string strategyName;
    int attendees;
};

struct BookingResult {
    bool approved;
    std::string strategyName;
    std::string reason;
};

// Strategy context: applies whichever booking strategy is currently set,
// plus the rule every booking shares (one reservation per room and time slot).
class BookingManager {
public:
    void setStrategy(std::unique_ptr<BookingStrategy> strategy);

    BookingResult bookClassroom(const Classroom& classroom, int attendees, int daysInAdvance,
                                const std::string& timeSlot);

    const std::vector<Reservation>& getReservations() const;

private:
    std::unique_ptr<BookingStrategy> strategy_;
    std::vector<Reservation> reservations_;
};
