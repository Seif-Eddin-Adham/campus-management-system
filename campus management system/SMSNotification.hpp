#pragma once

#include "Notification.hpp"

class SMSNotification : public Notification {
public:
    Delivery send(const Contact& to, const std::string& message) const override;
};
