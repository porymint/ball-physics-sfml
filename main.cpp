#include <SFML/Graphics.hpp>

int main()
{
    unsigned int w = 800, h = 800;
    float ballr = 50.f;
    sf::Vector2f g = {0, 9.8/30};
    sf::Vector2f ballpos = {w/2 - ballr, h/2 - ballr};
    sf::Vector2f ballvel = {0,0};

    sf::RenderWindow window(sf::VideoMode({w, h}), "ballwindow");
    sf::CircleShape ball(ballr);
    ball.setFillColor(sf::Color::Green);

    window.setPosition({0,0});
    window.setFramerateLimit(60);

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        window.clear();
        window.draw(ball);

        sf::Vector2i localPosition = sf::Mouse::getPosition();

        if (ballpos.y >= h-ballr*2) {
          ballvel.y = -ballvel.y*0.8f;
          ballpos.y = (h-ballr*2);
        }

        if (ballpos.y <= 0) {
          ballvel.y = -ballvel.y*0.8f;
          ballpos.y = (0);
        }

        ballvel += g;
        ballpos += ballvel;
        ball.setPosition(ballpos);


        window.display();
    }
}
