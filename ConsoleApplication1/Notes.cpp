#include <SFML/Graphics.hpp>
#include <iostream>
#include <fstream>
#include <string>
#include "Dialogue.h"
sf::String toSfString(const std::string& str)
{
    return sf::String::fromUtf8(str.begin(), str.end());
}

void RunNotes()
{
    sf::RenderWindow noteWindow(sf::VideoMode(400, 300), "Notes");
    sf::Font font;
    if (!font.loadFromFile("arial.ttf")) 
    {
        std::cout << "Ошибка: шрифт arial.ttf не найден!" << std::endl;
    }

    sf::String inputText = "";

    sf::Text noteText;
    noteText.setFont(font);
    noteText.setCharacterSize(20);
    noteText.setFillColor(sf::Color::White);
    noteText.setPosition(20.f, 20.f);

    bool isSaved = false;

    int action = 0;

    std::ifstream file("note.txt", std::ios::binary);
    if (file.is_open())
    {
        std::string line;
        std::getline(file, line);
        inputText = sf::String::fromUtf8(line.begin(), line.end());
        file.close();
    }

    sf::Text hintText;
    hintText.setFont(font);
    hintText.setCharacterSize(14);
    hintText.setFillColor(sf::Color::Yellow);
    hintText.setPosition(20.f, 250.f);
    hintText.setString(toSfString("Нажмите Enter, чтобы сохранить"));

    sf::RectangleShape doneButton(sf::Vector2f(150.f, 40.f));
    doneButton.setPosition(200.f, 240.f);
    doneButton.setFillColor(sf::Color(30, 150, 120));

    sf::Text doneText;
    doneText.setFont(font);
    doneText.setCharacterSize(18);
    doneText.setFillColor(sf::Color::White);
    doneText.setPosition(210.f, 250.f);
    doneText.setString(toSfString("Выполнено!"));

    while (noteWindow.isOpen())
    {
        sf::Event event;
        while (noteWindow.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                noteWindow.close();
            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
                noteWindow.close();

            if (event.type == sf::Event::TextEntered)
            {
                if (event.text.unicode == 8)
                {
                    if (inputText.getSize() > 0)
                    {
                        inputText.erase(inputText.getSize() - 1, 1);
                    }
                }
                else if (event.text.unicode == 13)
                {
                    std::ofstream outFile("note.txt", std::ios::binary);
                    if (outFile.is_open())
                    {
                        for (std::size_t i = 0; i < inputText.getSize(); ++i)
                        {
                            sf::Uint32 unicodeChar = inputText[i];

                            if (unicodeChar < 0x80)
                            {
                                outFile << static_cast<char>(unicodeChar);
                            }
                            else if (unicodeChar < 0x800) 
                            {
                                outFile << static_cast<char>(0xC0 | (unicodeChar >> 6));
                                outFile << static_cast<char>(0x80 | (unicodeChar & 0x3F));
                            }
                            else if (unicodeChar < 0x10000)
                            {
                                outFile << static_cast<char>(0xE0 | (unicodeChar >> 12));
                                outFile << static_cast<char>(0x80 | ((unicodeChar >> 6) & 0x3F));
                                outFile << static_cast<char>(0x80 | (unicodeChar & 0x3F));
                            }
                            else 
                            {
                                outFile << static_cast<char>(0xF0 | (unicodeChar >> 18));
                                outFile << static_cast<char>(0x80 | ((unicodeChar >> 12) & 0x3F));
                                outFile << static_cast<char>(0x80 | ((unicodeChar >> 6) & 0x3F));
                                outFile << static_cast<char>(0x80 | (unicodeChar & 0x3F));
                            }
                        }
                        outFile.close();
                        isSaved = true;
                        action = 1;
                        SetEmotion(3);
                    }
                }
                else if (event.text.unicode >= 32 && event.text.unicode != 127)
                {
                    inputText += event.text.unicode;
                    isSaved = false;
                }
            }

            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
            {
                sf::Vector2i mousePos = sf::Mouse::getPosition(noteWindow);
                if (doneButton.getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y)))
                {
                    std::ofstream clearFile("note.txt", std::ios::trunc);
                    clearFile.close();
                    action = 2;
                    SetEmotion(4);
                    noteWindow.close();
                }
            }
        }

        noteText.setString(inputText);

        if (isSaved)
        {
            hintText.setString(toSfString("Сохранено!"));
            hintText.setFillColor(sf::Color::Green);
        }
        else
        {
            hintText.setString(toSfString("Нажмите Enter, чтобы сохранить"));
            hintText.setFillColor(sf::Color::Yellow);
        }

        noteWindow.clear(sf::Color(40, 40, 40));
        noteWindow.draw(noteText);
        noteWindow.draw(hintText);
        noteWindow.draw(doneButton);
        noteWindow.draw(doneText);
        noteWindow.display();
    }

    if (action == 1)
    {
        ShowDialogue(toSfString("Заметка сохранена!"));
    }
    else if (action == 2)
    {
        ShowDialogue(toSfString("Молодец!"));
    }
}



