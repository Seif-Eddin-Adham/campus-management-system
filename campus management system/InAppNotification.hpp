#pragma once

#include "Notification.hpp"

class InAppNotification : public Notification {
public:
    Delivery send(const Contact& to, const std::string& message) const override;
};
