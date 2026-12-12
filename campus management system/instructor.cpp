
#include "Instructor.h"
#include <iostream>

Instructor::Instructor(int id, const std::string& instructorName,
    const std::string& instructorEmail)
{
    instructorID = id;
    name = instructorName;
    email = instructorEmail;
}

int Instructor::getInstructorID() const
{
    return instructorID;
}

std::string Instructor::getName() const
{
    return name;
}

std::string Instructor::getEmail() const
{
    return email;
}

void Instructor::displayInfo() const
{
    std::cout << "Instructor ID: " << instructorID << '\n';
    std::cout << "Name: " << name << '\n';
    std::cout << "Email: " << email << '\n';
}
