#pragma once

#include <memory>
#include <string>

#include "Notification.hpp"

// Decorator: wraps any Notification and changes the message on its way
// through. Decorators stack, so one notification can be both important and
// timestamped while the wrapped channel still decides how it is delivered.
class NotificationDecorator : public Notification {
public:
    explicit NotificationDecorator(std::unique_ptr<Notification> notification);

    Delivery send(const Contact& to, const std::string& message) const override;

protected:
    std::unique_ptr<Notification> notification_;
};
