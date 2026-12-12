#include "NotificationFactory.h"

#include "EmailNotification.h"
#include "SMSNotification.h"
#include "AppNotification.h"

#include <stdexcept>

std::unique_ptr<Notification>
NotificationFactory::createNotification(NotificationType type)
{
    switch (type)
    {
    case NotificationType::Email:
        return std::make_unique<EmailNotification>();

    case NotificationType::SMS:
        return std::make_unique<SMSNotification>();

    case NotificationType::InApp:
        return std::make_unique<InAppNotification>();

    default:
        throw std::invalid_argument("Unknown notification type!");
    }
}
