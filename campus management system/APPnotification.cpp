#include "AppNotification.h"
#include <iostream>

void InAppNotification::send(
    const std::string& recipient,
    const std::string& message)
{
    std::cout << "\n[APP NOTIFICATION]\n";

    std::cout << "Student: " << recipient << '\n';

    std::cout << "Message: " << message << '\n';

    std::cout << "In-app notification delivered successfully!\n";
}
