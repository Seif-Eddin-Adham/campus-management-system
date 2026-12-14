#pragma once

#include <string>

// Observer interface: anything that wants to hear about schedule changes.
class CourseObserver {
public:
    virtual void update(const std::string& courseCode,
                        const std::string& courseTitle,
                        const std::string& newSchedule) = 0;
    virtual ~CourseObserver() = default;
};
