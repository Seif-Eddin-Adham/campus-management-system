#include "NotificationDecorator.hpp"

using namespace std;

NotificationDecorator::NotificationDecorator(unique_ptr<Notification> notification)
    : notification_(move(notification)) {
}

Delivery NotificationDecorator::send(const Contact& to, const string& message) const {
    return notification_->send(to, message);
}
