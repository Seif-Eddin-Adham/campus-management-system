#pragma once

#include "CourseObserver.hpp"

// Subject interface: lets observers register, unregister and be notified.
class CourseSubject {
public:
    virtual void registerObserver(CourseObserver* o) = 0;
    virtual void removeObserver(CourseObserver* o) = 0;
    virtual void notifyObservers() = 0;
    virtual ~CourseSubject() = default;
};
