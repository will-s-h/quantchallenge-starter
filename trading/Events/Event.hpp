#pragma once
#include <vector>
#include <string>
#include "../template.hpp"

class Event {
public:
    virtual void triggerStrategies(std::vector<std::unique_ptr<Strategy>> &strategies) = 0;
};