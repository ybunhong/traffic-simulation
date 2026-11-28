#pragma once

#include <string>

enum class LightState
{
    Green,
    Yellow,
    Red
};

class TrafficLight
{
private:
    LightState state;
    float timer;
    float greenDuration;
    float yellowDuration;
    float redDuration;

public:
    TrafficLight(float greenDur = 4.f, float yellowDur = 1.5f, float redDur = 5.5f,
                 LightState initial = LightState::Green);

    void update(float dt);
    LightState getState() const;
    bool isGreen() const;
    std::string getStateName() const;
};
