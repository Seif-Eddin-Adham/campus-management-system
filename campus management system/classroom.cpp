
#include "Classroom.h"
#include <iostream>

Classroom::Classroom(const std::string& room,
    const std::string& buildingName,
    int roomCapacity)
{
    roomNumber = room;
    building = buildingName;
    capacity = roomCapacity;
}

std::string Classroom::getRoomNumber() const
{
    return roomNumber;
}

std::string Classroom::getBuilding() const
{
    return building;
}

int Classroom::getCapacity() const
{
    return capacity;
}

void Classroom::displayInfo() const
{
    std::cout << "Room: " << roomNumber << '\n';
    std::cout << "Building: " << building << '\n';
    std::cout << "Capacity: " << capacity << '\n';
}
