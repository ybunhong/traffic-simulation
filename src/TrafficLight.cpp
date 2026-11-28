#include "TrafficLight.hpp"

TrafficLight::TrafficLight(float greenDur, float yellowDur, float redDur, LightState initial)
    : state(initial),
      timer(0.f),
      greenDuration(greenDur),
      yellowDuration(yellowDur),
      redDuration(redDur)
{
}

void TrafficLight::update(float dt)
{
    timer += dt;

    if (state == LightState::Green && timer >= greenDuration)
    {
        state = LightState::Yellow;
        timer = 0.f;
    }
    else if (state == LightState::Yellow && timer >= yellowDuration)
    {
        state = LightState::Red;
        timer = 0.f;
    }
    else if (state == LightState::Red && timer >= redDuration)
    {
        state = LightState::Green;
        timer = 0.f;
    }
}

LightState TrafficLight::getState() const
{
    return state;
}

bool TrafficLight::isGreen() const
{
    return state == LightState::Green;
}

std::string TrafficLight::getStateName() const
{
    switch (state)
    {
        case LightState::Green:  return "GREEN";
        case LightState::Yellow: return "YELLOW";
        case LightState::Red:    return "RED";
    }
    return "UNKNOWN";
}
