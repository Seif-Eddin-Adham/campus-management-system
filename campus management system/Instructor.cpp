#include "Instructor.hpp"

#include <iostream>

using namespace std;

Instructor::Instructor(int id, const string& name, const string& email)
    : instructorID_(id), name_(name), email_(email) {
}

int Instructor::getInstructorID() const {
    return instructorID_;
}

string Instructor::getName() const {
    return name_;
}

string Instructor::getEmail() const {
    return email_;
}

void Instructor::displayInfo() const {
    cout << "Instructor ID: " << instructorID_ << '\n';
    cout << "Name: " << name_ << '\n';
    cout << "Email: " << email_ << '\n';
}
