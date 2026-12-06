#include <SFML/Graphics.hpp>
#include <iostream>
#include <fstream>
#include <string>

void RunNotes()
{
    sf::RenderWindow noteWindow(sf::VideoMode(400, 300), "Notes");
    sf::Font font;
    font.loadFromFile("arial.ttf");

    std::string inputText = "";

    sf::Text noteText;
    noteText.setFont(font);
    noteText.setCharacterSize(20);
    noteText.setFillColor(sf::Color::White);
    noteText.setPosition(20.f, 20.f);


    while (noteWindow.isOpen())
    {
        sf::Event event;
        while (noteWindow.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                noteWindow.close();
        }
        if (event.type == sf::Event::TextEntered)
        {
            if (event.text.unicode == 8)
            {
                if (!inputText.empty()) inputText.pop_back();
            }
            else if (event.text.unicode < 128)
            {
                inputText += static_cast<char>(event.text.unicode);
            }
        }

        noteText.setString(inputText);
        noteWindow.clear(sf::Color(40, 40, 40));
        noteWindow.draw(noteText);
        noteWindow.display();
    }

}
