#pragma once

#include <string>

// Available notification types
enum class NotificationType
{
    Email,
    SMS,
    InApp
};

// Abstract notification interface
class Notification
{
public:
    virtual void send(
        const std::string& recipient,
        const std::string& message
    ) = 0;

    virtual ~Notification() = default;
};

