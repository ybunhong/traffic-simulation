#pragma once

#include <vector>
#include "Vehicle.hpp"

enum class Direction
{
    North,
    South,
    East,
    West
};

struct PassedStats
{
    int passedCount = 0;
    float totalWaitTime = 0.f;
};

class Lane
{
private:
    Direction direction;
    float stopLine;
    float intersectionEnd;
    float roadLength;
    float spawnInterval;
    float spawnTimer;
    std::vector<Vehicle> vehicles;

public:
    Lane(Direction dir, float stopLine, float intersectionEnd, float roadLength,
         float spawnInterval = 2.5f);

    PassedStats update(float dt, bool lightIsGreen);

    int getQueueLength() const;
    const std::vector<Vehicle>& getVehicles() const;
    Direction getDirection() const;
    float getStopLine() const;
    float getRoadLength() const;
};
