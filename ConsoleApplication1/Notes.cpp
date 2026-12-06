#include <SFML/Graphics.hpp>
#include <iostream>
#include <fstream>
#include <string>

void RunNotes()
{
    sf::RenderWindow noteWindow(sf::VideoMode(400, 300), "Notes");
    sf::Font font;
    font.loadFromFile("arial.ttf");

    while (noteWindow.isOpen())
    {
        sf::Event event;
        while (noteWindow.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                noteWindow.close();
        }
        noteWindow.clear(sf::Color(40, 40, 40));
        noteWindow.display();
    }
}