#include <iostream>
#include <SFML/Graphics.hpp>
#include <cmath>

int main()
{
    unsigned int w = 800, h = 800;
    float ballr = 50.f, mass = 10.f, g = 9.8f, frames = 60.f;

    sf::Vector2f mg = {0, (g*mass)};
    sf::Vector2f ballpos = {w/2 - ballr, h/2 - ballr};
    sf::Vector2f ballvel = {};
    sf::Vector2f mousepos = {};

    sf::RenderWindow window(sf::VideoMode({w, h}), "ballwindow");
    sf::CircleShape ball(ballr);
    ball.setFillColor(sf::Color::Green);

    window.setPosition({0,0});
    window.setFramerateLimit(frames);

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        sf::Vertex mgline[] = {
          sf::Vertex{sf::Vector2f(ballpos.x+ballr, ballpos.y+ballr)},
          sf::Vertex{sf::Vector2f(ballpos.x+ballr, h)}
        };

        sf::Vertex mouseline[] = {
          sf::Vertex{sf::Vector2f(ballpos.x+ballr, ballpos.y+ballr)},
          sf::Vertex{sf::Vector2f(mousepos.x, mousepos.y)}
        }; 

        window.clear();

       if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
          mousepos = static_cast<sf::Vector2f>(sf::Mouse::getPosition(window));
          window.draw(mouseline, 2, sf::PrimitiveType::Lines);
          ballvel += mg+(mousepos-ballpos);
        } else {
          ballvel += mg;
        }
        ballpos += ballvel/60.f;
        ball.setPosition(ballpos);

        if (ballpos.y >= h-ballr*2) {
          ballvel.y = -ballvel.y*0.8f;
          ballpos.y = (h-ballr*2);
        }

        if (ballpos.y <= 0) {
          ballvel.y = -ballvel.y*0.8f;
          ballpos.y = (0);
        }

        if (ballpos.x >= w-ballr*2) {
          ballvel.x = -ballvel.x*0.8f;
          ballpos.x = (w-ballr*2);
        }

        if (ballpos.x <= 0) {
          ballvel.x = -ballvel.x*0.8;
          ballpos.x = 0;
        }

        window.draw(ball);
        window.draw(mgline, 2, sf::PrimitiveType::Lines);
        window.display();
    }
}
