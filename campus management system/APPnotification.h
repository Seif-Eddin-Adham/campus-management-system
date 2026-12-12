#pragma once

#include "Notification.h"

class InAppNotification : public Notification
{
public:
    void send(
        const std::string& recipient,
        const std::string& message
    ) override;
};
