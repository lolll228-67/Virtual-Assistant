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
            if (event.type == sf::Event::TextEntered)
            {
                if (event.text.unicode == 8)
                {
                    if (currentField == 0 && !eventName.empty()) eventName.pop_back();
                    else if (currentField == 1 && !eventDate.empty()) eventDate.pop_back();
                    else if (currentField == 2 && !eventTime.empty()) eventTime.pop_back();
                }
                else if (event.text.unicode == 13)
                {
                    if (currentField < 2) 
                    {
                        currentField++;
                    }
                    else 
                    {
                        std::ofstream outFile("reminders.txt", std::ios::app);
                        if (outFile.is_open())
                        {
                            outFile << eventName << " " << eventDate << " " << eventTime << "\n";
                            outFile.close();
                            reminderWindow.close();
                        }
                    }
                }
                else if (event.text.unicode >= 32 && event.text.unicode != 127)
                {
                    if (currentField == 0) eventName += static_cast<char>(event.text.unicode);
                    else if (currentField == 1) eventDate += static_cast<char>(event.text.unicode);
                    else if (currentField == 2) eventTime += static_cast<char>(event.text.unicode);
                }
            }
        }

        nameText.setString(toSfString("Событие: ") + sf::String::fromUtf8(eventName.begin(), eventName.end()) + (currentField == 0 ? "_" : ""));
        dateText.setString(toSfString("Дата (ДД.ММ): ") + sf::String::fromUtf8(eventDate.begin(), eventDate.end()) + (currentField == 1 ? "_" : ""));
        timeText.setString(toSfString("Время (ЧЧ:ММ): ") + sf::String::fromUtf8(eventTime.begin(), eventTime.end()) + (currentField == 2 ? "_" : ""));

        nameText.setFillColor(currentField == 0 ? sf::Color::Green : sf::Color::White);
        dateText.setFillColor(currentField == 1 ? sf::Color::Green : sf::Color::White);
        timeText.setFillColor(currentField == 2 ? sf::Color::Green : sf::Color::White);

        reminderWindow.clear(sf::Color(40, 40, 40));
        reminderWindow.draw(titleText);
        reminderWindow.draw(nameText);
        reminderWindow.draw(dateText);
        reminderWindow.draw(timeText);
        reminderWindow.draw(hintText);
        reminderWindow.display();
    }
}



