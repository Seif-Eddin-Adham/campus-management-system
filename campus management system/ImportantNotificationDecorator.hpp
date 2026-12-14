#pragma once

#include "NotificationDecorator.hpp"

// Concrete decorator: marks the message as important.
class ImportantNotificationDecorator : public NotificationDecorator {
public:
    using NotificationDecorator::NotificationDecorator;

    Delivery send(const Contact& to, const std::string& message) const override;
};
