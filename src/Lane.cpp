#include "Lane.hpp"

Lane::Lane(Direction dir, float stopLine, float intersectionEnd, float roadLength,
           float spawnInterval)
    : direction(dir),
      stopLine(stopLine),
      intersectionEnd(intersectionEnd),
      roadLength(roadLength),
      spawnInterval(spawnInterval),
      spawnTimer(0.f)
{
}

PassedStats Lane::update(float dt, bool lightIsGreen)
{
    PassedStats stats;

    // 1. Update vehicles front-to-back so each car follows the one ahead
    for (std::size_t i = 0; i < vehicles.size(); ++i)
    {
        const Vehicle* carAhead = (i == 0) ? nullptr : &vehicles[i - 1];
        vehicles[i].update(dt, lightIsGreen, stopLine, carAhead);

        // 2. Count vehicle once as soon as it exits the intersection
        if (!vehicles[i].hasPassed() && vehicles[i].getPosition() > intersectionEnd)
        {
            vehicles[i].markPassed();
            stats.passedCount++;
            stats.totalWaitTime += vehicles[i].getWaitTime();
        }
    }

    // 3. Remove vehicles that have completely left the road
    while (!vehicles.empty() &&
           (vehicles.front().getPosition() - vehicles.front().getLength() > roadLength))
    {
        vehicles.erase(vehicles.begin());
    }

    // 4. Spawn new vehicle on a timer (only if entry space is clear)
    spawnTimer += dt;
    if (spawnTimer >= spawnInterval)
    {
        constexpr float MIN_SPAWN_CLEARANCE = 60.f;
        bool hasSpace = vehicles.empty() ||
                        (vehicles.back().getPosition() - vehicles.back().getLength() > MIN_SPAWN_CLEARANCE);

        if (hasSpace)
        {
            vehicles.emplace_back(0.f);
            spawnTimer = 0.f;
        }
        else
        {
            // Keep timer ready so a car spawns as soon as space opens up
            spawnTimer = spawnInterval;
        }
    }

    return stats;
}

int Lane::getQueueLength() const
{
    int count = 0;
    for (const Vehicle& v : vehicles)
    {
        if (v.isWaiting())
        {
            count++;
        }
    }
    return count;
}

const std::vector<Vehicle>& Lane::getVehicles() const { return vehicles; }
Direction Lane::getDirection() const { return direction; }
float Lane::getStopLine() const { return stopLine; }
float Lane::getRoadLength() const { return roadLength; }
