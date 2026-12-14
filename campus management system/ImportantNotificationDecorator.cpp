#include "ImportantNotificationDecorator.hpp"

using namespace std;

Delivery ImportantNotificationDecorator::send(const Contact& to, const string& message) const {
    return notification_->send(to, "[IMPORTANT] " + message);
}
