#pragma once
#include <vector>
#include <queue>
#include "Events/Event.hpp"

class StrategiesOrchestrator {
    std::vector<std::unique_ptr<Strategy>> strategies;
    std::queue<std::unique_ptr<Event>> events;

public:
    StrategiesOrchestrator(std::vector<std::unique_ptr<Strategy>> strategies_, std::queue<std::unique_ptr<Event>> events_): strategies(std::move(strategies_)), events(std::move(events_)) {
    }

    void runStrategies() {
        while(!events.empty()) {
            events.front()->triggerStrategies(strategies);
        }
    }
};