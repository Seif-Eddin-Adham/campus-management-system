#pragma once

#include <memory>

#include "Notification.hpp"

// Simple Factory: the one place that decides which Notification class to build.
class NotificationFactory {
public:
    static std::unique_ptr<Notification> createNotification(NotificationType type);
};
