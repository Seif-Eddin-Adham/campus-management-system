#include "SMSNotification.hpp"

using namespace std;

Delivery SMSNotification::send(const Contact& to, const string& message) const {
    return { "SMS", "Student ID: " + to_string(to.id), message };
}
