#include <SFML/Graphics.hpp>
#include <iostream>
#include "Simulation.hpp"

namespace
{
    constexpr float WINDOW_W = 800.f;
    constexpr float WINDOW_H = 600.f;
    constexpr float CAR_WIDTH = 20.f;

    sf::Color lightToColor(LightState state)
    {
        switch (state)
        {
            case LightState::Green:  return sf::Color::Green;
            case LightState::Yellow: return sf::Color::Yellow;
            case LightState::Red:    return sf::Color::Red;
        }
        return sf::Color::White;
    }

    // Maps a 1D lane coordinate (direction + position) to an SFML rectangle on screen
    sf::RectangleShape makeCarShape(Direction dir, const Vehicle& v)
    {
        float pos = v.getPosition();
        float len = v.getLength();
        sf::RectangleShape shape;

        switch (dir)
        {
            case Direction::East:
                shape.setSize({len, CAR_WIDTH});
                shape.setPosition({pos - len, 320.f});
                shape.setFillColor(sf::Color(220, 70, 70));   // Red
                break;
            case Direction::West:
                shape.setSize({len, CAR_WIDTH});
                shape.setPosition({WINDOW_W - pos, 260.f});
                shape.setFillColor(sf::Color(235, 140, 50));  // Orange
                break;
            case Direction::South:
                shape.setSize({CAR_WIDTH, len});
                shape.setPosition({360.f, pos - len});
                shape.setFillColor(sf::Color(70, 150, 235));  // Blue
                break;
            case Direction::North:
                shape.setSize({CAR_WIDTH, len});
                shape.setPosition({420.f, WINDOW_H - pos});
                shape.setFillColor(sf::Color(80, 200, 190));  // Cyan
                break;
        }

        // Subtle outline so queued cars are clearly distinct
        shape.setOutlineThickness(1.f);
        shape.setOutlineColor(sf::Color::Black);
        return shape;
    }
}

int main()
{
    sf::RenderWindow window(sf::VideoMode(800, 600), "Traffic Simulation");
    window.setFramerateLimit(60);

    // Grass background & roads
    sf::RectangleShape horizontalRoad({WINDOW_W, 120.f});
    horizontalRoad.setPosition({0.f, 240.f});
    horizontalRoad.setFillColor(sf::Color(55, 55, 60));

    sf::RectangleShape verticalRoad({120.f, WINDOW_H});
    verticalRoad.setPosition({340.f, 0.f});
    verticalRoad.setFillColor(sf::Color(55, 55, 60));

    // Yellow center divider lines (4 road arms)
    sf::RectangleShape divWest({330.f, 2.f});
    divWest.setPosition({0.f, 299.f});
    divWest.setFillColor(sf::Color(230, 190, 40));

    sf::RectangleShape divEast({330.f, 2.f});
    divEast.setPosition({470.f, 299.f});
    divEast.setFillColor(sf::Color(230, 190, 40));

    sf::RectangleShape divNorth({2.f, 230.f});
    divNorth.setPosition({399.f, 0.f});
    divNorth.setFillColor(sf::Color(230, 190, 40));

    sf::RectangleShape divSouth({2.f, 230.f});
    divSouth.setPosition({399.f, 370.f});
    divSouth.setFillColor(sf::Color(230, 190, 40));

    // 4 white stop lines (one per lane)
    sf::RectangleShape stopEast({5.f, 56.f});
    stopEast.setPosition({330.f, 302.f});

    sf::RectangleShape stopWest({5.f, 56.f});
    stopWest.setPosition({465.f, 242.f});

    sf::RectangleShape stopSouth({56.f, 5.f});
    stopSouth.setPosition({342.f, 230.f});

    sf::RectangleShape stopNorth({56.f, 5.f});
    stopNorth.setPosition({402.f, 365.f});

    // 4 traffic lights at the intersection corners
    sf::CircleShape lightEast(10.f);   lightEast.setPosition({312.f, 368.f});
    sf::CircleShape lightWest(10.f);   lightWest.setPosition({468.f, 212.f});
    sf::CircleShape lightSouth(10.f);  lightSouth.setPosition({312.f, 212.f});
    sf::CircleShape lightNorth(10.f);  lightNorth.setPosition({468.f, 368.f});

    Simulation sim;
    sf::Clock clock;
    float metricsTimer = 0.f;

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        float dt = clock.restart().asSeconds();
        // Clamp dt in case window is dragged/paused
        if (dt > 0.1f) dt = 0.1f;

        sim.update(dt);

        // Print metrics to console every 5 seconds
        metricsTimer += dt;
        if (metricsTimer >= 5.0f)
        {
            sim.printMetrics();
            metricsTimer = 0.f;
        }

        // Update traffic light colors from Simulation state
        sf::Color ewColor = lightToColor(sim.getEWLight().getState());
        sf::Color nsColor = lightToColor(sim.getNSLight().getState());
        lightEast.setFillColor(ewColor);
        lightWest.setFillColor(ewColor);
        lightSouth.setFillColor(nsColor);
        lightNorth.setFillColor(nsColor);

        // Render
        window.clear(sf::Color(40, 110, 50)); // Grass background
        window.draw(horizontalRoad);
        window.draw(verticalRoad);
        window.draw(divWest);
        window.draw(divEast);
        window.draw(divNorth);
        window.draw(divSouth);
        window.draw(stopEast);
        window.draw(stopWest);
        window.draw(stopSouth);
        window.draw(stopNorth);
        window.draw(lightEast);
        window.draw(lightWest);
        window.draw(lightSouth);
        window.draw(lightNorth);

        // Draw every car across all 4 lanes
        for (const Lane& lane : sim.getLanes())
        {
            for (const Vehicle& v : lane.getVehicles())
            {
                window.draw(makeCarShape(lane.getDirection(), v));
            }
        }

        window.display();
    }

    std::cout << "\n--- Final Simulation Summary ---\n";
    sim.printMetrics();
    return 0;
}
