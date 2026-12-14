#include "EmailNotification.hpp"

using namespace std;

Delivery EmailNotification::send(const Contact& to, const string& message) const {
    return { "Email", to.email, message };
}
