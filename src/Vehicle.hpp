#pragma once

class Vehicle
{
private:
    float position;
    float speed;
    float length;
    bool waiting;
    float waitTime;
    bool passedIntersection;

public:
    Vehicle(float startPos = 0.f, float speed = 150.f, float length = 40.f);

    void update(float dt, bool lightIsGreen, float stopLine, const Vehicle* carAhead = nullptr);

    float getPosition() const;
    float getLength() const;
    bool isWaiting() const;
    float getWaitTime() const;
    bool hasPassed() const;

    void markPassed();
};
