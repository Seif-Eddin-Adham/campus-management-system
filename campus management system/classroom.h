
#pragma once
#include <string>

class Classroom
{
private:
    std::string roomNumber;
    std::string building;
    int capacity;

public:
    Classroom(const std::string& room,
        const std::string& buildingName,
        int roomCapacity);

    std::string getRoomNumber() const;
    std::string getBuilding() const;
    int getCapacity() const;

    void displayInfo() const;
};
