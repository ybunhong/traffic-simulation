#include "Vehicle.hpp"

Vehicle::Vehicle(float startPos, float speed, float length)
    : position(startPos),
      speed(speed),
      length(length),
      waiting(false),
      waitTime(0.f),
      passedIntersection(false)
{
}

void Vehicle::update(float dt, bool lightIsGreen, float stopLine, const Vehicle* carAhead)
{
    constexpr float STOP_MARGIN = 10.f;
    constexpr float SAFE_GAP = 15.f;

    bool atStopLine = (position >= stopLine - STOP_MARGIN && position <= stopLine);
    bool blockedByLight = (!lightIsGreen && atStopLine);

    bool blockedByCar = false;
    if (carAhead != nullptr)
    {
        float carAheadRear = carAhead->getPosition() - carAhead->getLength();
        float gap = carAheadRear - position;
        if (gap <= SAFE_GAP)
        {
            blockedByCar = true;
        }
    }

    bool canMove = !blockedByLight && !blockedByCar;

    if (canMove)
    {
        waiting = false;
        position += speed * dt;
    }
    else
    {
        waiting = true;
        waitTime += dt;
    }
}

float Vehicle::getPosition() const { return position; }
float Vehicle::getLength() const { return length; }
bool Vehicle::isWaiting() const { return waiting; }
float Vehicle::getWaitTime() const { return waitTime; }
bool Vehicle::hasPassed() const { return passedIntersection; }

void Vehicle::markPassed() { passedIntersection = true; }
