#pragma once

#include <string>


enum class NotificationType
{
    Email,
    SMS,
    InApp
};


class Notification
{
public:
    virtual void send(
        const std::string& recipient,
        const std::string& message
    ) = 0;

    virtual ~Notification() = default;
};

