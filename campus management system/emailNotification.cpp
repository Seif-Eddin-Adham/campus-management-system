#include "EmailNotification.h"
#include <iostream>

void EmailNotification::send(
    const std::string& recipient,
    const std::string& message)
{
    std::cout << "\n[EMAIL NOTIFICATION]\n";

    std::cout << "To: " << recipient << '\n';

    std::cout << "Message: " << message << '\n';

    std::cout << "Email notification sent successfully!\n";
}
