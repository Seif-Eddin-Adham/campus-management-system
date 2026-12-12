#include "SMSNotification.h"
#include <iostream>

void SMSNotification::send(
    const std::string& recipient,
    const std::string& message)
{
    std::cout << "\n[SMS NOTIFICATION]\n";

    std::cout << "Recipient: " << recipient << '\n';

    std::cout << "Message: " << message << '\n';

    std::cout << "SMS notification sent successfully!\n";
}
