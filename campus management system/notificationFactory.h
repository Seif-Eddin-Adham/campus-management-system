#pragma once

#include <memory>
#include "Notification.h"

class NotificationFactory
{
public:
    static std::unique_ptr<Notification> createNotification(
        NotificationType type
    );
};
