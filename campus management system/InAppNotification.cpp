#include "InAppNotification.hpp"

using namespace std;

Delivery InAppNotification::send(const Contact& to, const string& message) const {
    return { "In-App", to.name, message };
}
