// ConsoleApplication1.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//
#include <SFML/Graphics.hpp>
#include <iostream>

int main()
{
    setlocale(LC_ALL, "Russian");
    sf::RenderWindow window(sf::VideoMode(800, 600), "My Assistant");
    window.setFramerateLimit(60);
    sf::Texture textureOpen, textureClosed;
    sf::Sprite girlSprite;

    if (!textureOpen.loadFromFile("girl_open.png") || !textureClosed.loadFromFile("girl_closed.png"))
    {
        std::cout << "ОШИБКА: Не найдены файлы картинок!" << std::endl;
        std::cout << "Положите girl_open.png и girl_closed.png в папку, где находится .exe файл." << std::endl;
        return -1;
    }
    girlSprite.setTexture(textureOpen);
    girlSprite.setPosition(300.f, 200.f);
    bool isHovered = false;
    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
        }
        sf::Vector2i mousePos = sf::Mouse::getPosition(window);
        if (girlSprite.getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y)))
        {
            if (!isHovered) 
            {
                isHovered = true;
                girlSprite.setTexture(textureClosed);
            }
        }
        else
        {
            if (isHovered)
            {
                isHovered = false;
                girlSprite.setTexture(textureOpen);
            }
        }
        window.clear(sf::Color::Transparent);
        window.draw(girlSprite);
        window.display();
    }
    return 0;
}
