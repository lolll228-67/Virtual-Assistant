#include <SFML/Graphics.hpp>
#include <iostream>

void RunCalculator()
{
    sf::RenderWindow calcWindow(sf::VideoMode(400, 500), "Calculator");

    sf::Font font;
    if (!font.loadFromFile("arial.ttf")) {
        std::cout << "Ошибка шрифта в калькуляторе!" << std::endl;
    }
    sf::Text text("Calculator Works", font, 24);
    text.setFillColor(sf::Color::White);
    text.setPosition(50.f, 200.f);

    while (calcWindow.isOpen())
    {
        sf::Event event;
        while (calcWindow.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                calcWindow.close();
            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
                calcWindow.close();
        }

        calcWindow.clear(sf::Color(30, 30, 30));
        calcWindow.draw(text);
        calcWindow.display();
    }
}
