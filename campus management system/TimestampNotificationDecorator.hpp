#pragma once

#include "NotificationDecorator.hpp"

// Concrete decorator: adds the date and time the notification was sent.
class TimestampNotificationDecorator : public NotificationDecorator {
public:
    using NotificationDecorator::NotificationDecorator;

    Delivery send(const Contact& to, const std::string& message) const override;
};
