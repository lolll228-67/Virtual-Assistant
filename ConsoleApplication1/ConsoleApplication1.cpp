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
}