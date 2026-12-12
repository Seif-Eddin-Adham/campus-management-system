
#pragma once

#include "CourseObserver.h"

class CourseSubject
{
public:
    virtual void attachObserver(CourseObserver* observer) = 0;

    virtual void detachObserver(CourseObserver* observer) = 0;

    virtual void notifyObservers() = 0;

    virtual ~CourseSubject() = default;
};
