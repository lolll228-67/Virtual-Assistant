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

    std::string savedText = "";
    bool isSaved = false;

    std::ifstream file("note.txt");
    if (file.is_open()) 
    {
        std::getline(file, savedText);
        inputText = savedText;
        file.close();
    }
    sf::Text hintText("Нажмите Enter, чтобы сохранить", font, 14);
    hintText.setFillColor(sf::Color::Yellow);
    hintText.setPosition(20.f, 250.f);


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
            else if (event.text.unicode == 13) 
            {
                std::ofstream outFile("note.txt");
                if (outFile.is_open())
                {
                    outFile << inputText;
                    outFile.close();
                    isSaved = true;
                }
            }

            else if (event.text.unicode < 128)
            {
                inputText += static_cast<char>(event.text.unicode);
            }
        }

        noteText.setString(inputText);
        if (isSaved) {
            hintText.setString("Сохранено!");
            hintText.setFillColor(sf::Color::Green);
        }
        else {
            hintText.setString("Нажмите Enter, чтобы сохранить");
            hintText.setFillColor(sf::Color::Yellow);
        }
        noteWindow.clear(sf::Color(40, 40, 40));
        noteWindow.draw(noteText);
        noteWindow.draw(hintText);
        noteWindow.display();
    }

}
