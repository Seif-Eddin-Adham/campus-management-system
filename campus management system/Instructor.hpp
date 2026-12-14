#pragma once

#include <string>

class Instructor {
public:
    Instructor(int id, const std::string& name, const std::string& email);

    int getInstructorID() const;
    std::string getName() const;
    std::string getEmail() const;

    void displayInfo() const;

private:
    int instructorID_;
    std::string name_;
    std::string email_;
};
