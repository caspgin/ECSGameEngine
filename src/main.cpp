#include <SFML/Graphics.hpp>
#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/System/Vector2.hpp>

int main() {
    auto window =
        sf::RenderWindow(sf::VideoMode({1920u, 1080u}), "CMake SFML Project");

    sf::CircleShape circle(50.f);
    circle.setFillColor(sf::Color::Green);
    circle.setPosition({375, 275});
    sf::Vector2f speed(100.0f, 100.0f);
    sf::Vector2u windowSize = window.getSize();
    sf::Clock clock;
    sf::Font font;
    sf::Text text(font, "Circle");
    text.setPosition({375, 275});
    text.setFillColor(sf::Color::White);

    while (window.isOpen()) {
        sf::Time deltaTime = clock.restart();

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        circle.move(speed * deltaTime.asSeconds());
        if (circle.getPosition().x + 2 * circle.getRadius() >= windowSize.x ||
            circle.getPosition().x <= 0) {
            speed.x = -speed.x;
        }
        // Bouncing off the bottom or top side.
        if (circle.getPosition().y + 2 * circle.getRadius() >= windowSize.y ||
            circle.getPosition().y <= 0) {
            speed.y = -speed.y;
        }

        window.clear(sf::Color::Black);
        window.draw(circle);

        window.display();
    }

    return 0;
}
