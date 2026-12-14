#pragma once

#include <string>

class Classroom {
public:
    Classroom(const std::string& roomNumber, const std::string& building, int capacity);

    std::string getRoomNumber() const;
    std::string getBuilding() const;
    int getCapacity() const;

    void displayInfo() const;

private:
    std::string roomNumber_;
    std::string building_;
    int capacity_;
};
