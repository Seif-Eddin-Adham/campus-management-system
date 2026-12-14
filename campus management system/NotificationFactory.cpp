#include "NotificationFactory.hpp"

#include <stdexcept>

#include "EmailNotification.hpp"
#include "InAppNotification.hpp"
#include "SMSNotification.hpp"

using namespace std;

unique_ptr<Notification> NotificationFactory::createNotification(NotificationType type) {
    switch (type) {
    case NotificationType::Email:
        return make_unique<EmailNotification>();
    case NotificationType::SMS:
        return make_unique<SMSNotification>();
    case NotificationType::InApp:
        return make_unique<InAppNotification>();
    }
    throw invalid_argument("Unknown notification type!");
}
