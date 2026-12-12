#pragma once

#include <string>

class CourseObserver
{
public:
    virtual void update(
        const std::string& courseCode,
        const std::string& courseTitle,
        const std::string& newSchedule
    ) = 0;

    virtual ~CourseObserver() = default;
};
