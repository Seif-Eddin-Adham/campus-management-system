
#pragma once
#include <string>

class Instructor
{
private:
    int instructorID;
    std::string name;
    std::string email;

public:
    Instructor(int id, const std::string& instructorName,
        const std::string& instructorEmail);

    int getInstructorID() const;
    std::string getName() const;
    std::string getEmail() const;

    void displayInfo() const;
};
