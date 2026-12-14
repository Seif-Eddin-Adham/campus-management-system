#pragma once

#include <string>

enum class NotificationType {
    Email,
    SMS,
    InApp
};

// Who a notification goes to. Each channel picks the field it needs.
struct Contact {
    int id;
    std::string name;
    std::string email;
};

// The record of one notification that a channel delivered.
struct Delivery {
    std::string channel;
    std::string recipient;
    std::string message;
};

// Product interface of the Factory pattern and Component of the Decorator pattern.
class Notification {
public:
    virtual Delivery send(const Contact& to, const std::string& message) const = 0;
    virtual ~Notification() = default;
};
