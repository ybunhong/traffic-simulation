#pragma once

#include <vector>
#include "Lane.hpp"
#include "TrafficLight.hpp"

class Simulation
{
private:
    TrafficLight nsLight;
    TrafficLight ewLight;
    std::vector<Lane> lanes;

    float simTime;
    int totalPassed;
    float totalWaitTime;

public:
    Simulation();

    void update(float dt);

    const TrafficLight& getNSLight() const;
    const TrafficLight& getEWLight() const;
    const std::vector<Lane>& getLanes() const;

    // Traffic Metrics
    float getSimTime() const;
    int getTotalPassed() const;
    float getAverageWaitTime() const;
    float getThroughputPerMinute() const;
    int getTotalQueueLength() const;

    void printMetrics() const;
};
