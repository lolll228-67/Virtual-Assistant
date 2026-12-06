#include <SFML/Graphics.hpp>
#include <iostream>
#include <fstream>
#include <string>
#include <ctime>

sf::String toSfString(const std::string& str)
{
    return sf::String::fromUtf8(str.begin(), str.end());
}


void RunReminders()
{
    sf::RenderWindow reminderWindow(sf::VideoMode(400, 300), "Reminders");
    sf::Font font;
    font.loadFromFile("arial.ttf");
    sf::Text titleText;
    titleText.setFont(font);
    titleText.setString(toSfString("Новое напоминание"));
    titleText.setCharacterSize(24);
    titleText.setFillColor(sf::Color::White);
    titleText.setPosition(20.f, 20.f);

    sf::Text nameText; nameText.setFont(font); nameText.setCharacterSize(18); nameText.setPosition(20.f, 70.f);
    sf::Text dateText; dateText.setFont(font); dateText.setCharacterSize(18); dateText.setPosition(20.f, 110.f);
    sf::Text timeText; timeText.setFont(font); timeText.setCharacterSize(18); timeText.setPosition(20.f, 150.f);

    std::string eventName = "";
    std::string eventDate = "";
    std::string eventTime = "";
    int currentField = 0; 

    sf::Text hintText;
    hintText.setFont(font);
    hintText.setString(toSfString("Введите данные. Enter - сменить поле / Сохранить"));
    hintText.setCharacterSize(12);
    hintText.setFillColor(sf::Color::Yellow);
    hintText.setPosition(20.f, 260.f);

    while (reminderWindow.isOpen())
    {
        sf::Event event;
        while (reminderWindow.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                reminderWindow.close();
        }
        reminderWindow.clear(sf::Color(40, 40, 40));
        reminderWindow.draw(titleText);
        reminderWindow.draw(nameText);
        reminderWindow.draw(dateText);
        reminderWindow.draw(timeText);
        reminderWindow.draw(hintText);
        reminderWindow.display();
    }
}



