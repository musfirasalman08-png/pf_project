#include <SFML/Graphics.hpp>
#include <SFML/Window/Keyboard.hpp>

#include <algorithm>
#include <iostream>
#include <optional>

int main()
{
    sf::RenderWindow window(sf::VideoMode({900, 600}), "SFML 3 - Setup verified");
    window.setFramerateLimit(60);

    constexpr float radius = 26.0F;
    sf::CircleShape ball(radius);
    ball.setFillColor(sf::Color(90, 190, 255));
    ball.setPosition({100.0F, 100.0F});

    sf::RectangleShape paddle({150.0F, 18.0F});
    paddle.setFillColor(sf::Color(255, 195, 90));
    paddle.setPosition({375.0F, 545.0F});

    sf::Vector2f velocity{250.0F, 190.0F};
    sf::Clock frameClock;

    std::cout << "SFML 3 is running. Use Left/Right arrows; press Escape to exit.\n";

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
            else if (const auto* key = event->getIf<sf::Event::KeyPressed>())
            {
                if (key->scancode == sf::Keyboard::Scancode::Escape)
                    window.close();
            }
        }

        if (!window.isOpen())
            break;

        const float dt = frameClock.restart().asSeconds();
        const auto size = window.getSize();
        const float width = static_cast<float>(size.x);
        const float height = static_cast<float>(size.y);
        const float diameter = radius * 2.0F;

        sf::Vector2f ballPosition = ball.getPosition();
        ballPosition.x += velocity.x * dt;
        ballPosition.y += velocity.y * dt;

        if (ballPosition.x < 0.0F || ballPosition.x + diameter > width)
            velocity.x = -velocity.x;
        if (ballPosition.y < 0.0F || ballPosition.y + diameter > height)
            velocity.y = -velocity.y;

        ballPosition.x = std::clamp(ballPosition.x, 0.0F, width - diameter);
        ballPosition.y = std::clamp(ballPosition.y, 0.0F, height - diameter);
        ball.setPosition(ballPosition);

        sf::Vector2f paddlePosition = paddle.getPosition();
        constexpr float paddleSpeed = 460.0F;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
            paddlePosition.x -= paddleSpeed * dt;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
            paddlePosition.x += paddleSpeed * dt;

        const float maxX = std::max(0.0F, width - paddle.getSize().x);
        paddlePosition.x = std::clamp(paddlePosition.x, 0.0F, maxX);
        paddle.setPosition(paddlePosition);

        window.clear(sf::Color(18, 24, 38));
        window.draw(ball);
        window.draw(paddle);
        window.display();
    }

    std::cout << "Demo closed cleanly.\n";
    return 0;
}
