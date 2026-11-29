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
}
