#include "TimestampNotificationDecorator.hpp"

#include <ctime>
#include <iomanip>
#include <sstream>

using namespace std;

namespace {

string currentTime() {
    time_t now = time(nullptr);
    tm localTime{};

    // localtime shares one buffer between threads, and the web server
    // answers on several threads, so use the thread-safe variant.
#ifdef _WIN32
    localtime_s(&localTime, &now);
#else
    localtime_r(&now, &localTime);
#endif

    ostringstream text;
    text << put_time(&localTime, "%Y-%m-%d %H:%M:%S");
    return text.str();
}

}

Delivery TimestampNotificationDecorator::send(const Contact& to, const string& message) const {
    return notification_->send(to, message + "\nSent at: " + currentTime());
}
