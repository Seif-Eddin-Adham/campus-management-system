#include "Classroom.hpp"

#include <iostream>

using namespace std;

Classroom::Classroom(const string& roomNumber, const string& building, int capacity)
    : roomNumber_(roomNumber), building_(building), capacity_(capacity) {
}

string Classroom::getRoomNumber() const {
    return roomNumber_;
}

string Classroom::getBuilding() const {
    return building_;
}

int Classroom::getCapacity() const {
    return capacity_;
}

void Classroom::displayInfo() const {
    cout << "Room: " << roomNumber_ << '\n';
    cout << "Building: " << building_ << '\n';
    cout << "Capacity: " << capacity_ << '\n';
}
