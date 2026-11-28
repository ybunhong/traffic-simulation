#include "Simulation.hpp"
#include <iomanip>
#include <iostream>

Simulation::Simulation()
    : nsLight(4.0f, 1.5f, 5.5f, LightState::Green),
      ewLight(4.0f, 1.5f, 5.5f, LightState::Red),
      simTime(0.f),
      totalPassed(0),
      totalWaitTime(0.f)
{
    // 4-way intersection sized to match an 800x600 crossroad
    // Vertical road (600px): intersection spans [240, 360], stopLine = 230
    // Horizontal road (800px): intersection spans [340, 460], stopLine = 330
    lanes.emplace_back(Direction::North, 230.f, 360.f, 600.f, 2.8f);
    lanes.emplace_back(Direction::South, 230.f, 360.f, 600.f, 3.2f);
    lanes.emplace_back(Direction::East,  330.f, 460.f, 800.f, 1.8f);
    lanes.emplace_back(Direction::West,  330.f, 460.f, 800.f, 2.2f);
}

void Simulation::update(float dt)
{
    simTime += dt;
    nsLight.update(dt);
    ewLight.update(dt);

    for (Lane& lane : lanes)
    {
        bool isNS = (lane.getDirection() == Direction::North ||
                     lane.getDirection() == Direction::South);
        bool lightIsGreen = isNS ? nsLight.isGreen() : ewLight.isGreen();

        PassedStats stats = lane.update(dt, lightIsGreen);
        totalPassed += stats.passedCount;
        totalWaitTime += stats.totalWaitTime;
    }
}

const TrafficLight& Simulation::getNSLight() const { return nsLight; }
const TrafficLight& Simulation::getEWLight() const { return ewLight; }
const std::vector<Lane>& Simulation::getLanes() const { return lanes; }

float Simulation::getSimTime() const { return simTime; }
int Simulation::getTotalPassed() const { return totalPassed; }

float Simulation::getAverageWaitTime() const
{
    return totalPassed > 0 ? totalWaitTime / static_cast<float>(totalPassed) : 0.f;
}

float Simulation::getThroughputPerMinute() const
{
    return simTime > 0.f ? (static_cast<float>(totalPassed) / simTime) * 60.f : 0.f;
}

int Simulation::getTotalQueueLength() const
{
    int total = 0;
    for (const Lane& lane : lanes)
    {
        total += lane.getQueueLength();
    }
    return total;
}

void Simulation::printMetrics() const
{
    std::cout << std::fixed << std::setprecision(2)
              << "[t=" << simTime << "s] "
              << "Passed: " << totalPassed
              << " | Avg Wait: " << getAverageWaitTime() << "s"
              << " | Throughput: " << getThroughputPerMinute() << " cars/min"
              << " | Queues (N/S/E/W): "
              << lanes[0].getQueueLength() << "/"
              << lanes[1].getQueueLength() << "/"
              << lanes[2].getQueueLength() << "/"
              << lanes[3].getQueueLength() << "\n";
}
