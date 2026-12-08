#include <SFML/Graphics.hpp>
#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include "Dialogue.h"



sf::String toRus(const std::string& str)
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
    titleText.setString(toRus("Новое напоминание"));
    titleText.setCharacterSize(24);
    titleText.setFillColor(sf::Color::White);
    titleText.setPosition(20.f, 20.f);

    sf::Text nameText; nameText.setFont(font); nameText.setCharacterSize(18); nameText.setPosition(20.f, 70.f);
    sf::Text dateText; dateText.setFont(font); dateText.setCharacterSize(18); dateText.setPosition(20.f, 110.f);
    sf::Text timeText; timeText.setFont(font); timeText.setCharacterSize(18); timeText.setPosition(20.f, 150.f);

    sf::String eventName = "";
    sf::String eventDate = "";
    sf::String eventTime = "";
    int currentField = 0; 

    bool isSavedReminder = false;

    sf::Text hintText;
    hintText.setFont(font);
    hintText.setString(toRus("Введите данные. Enter - сменить поле / Сохранить"));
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
                    if (currentField == 0 && eventName.getSize() > 0) eventName.erase(eventName.getSize() - 1, 1);
                    else if (currentField == 1 && eventDate.getSize() > 0) eventDate.erase(eventDate.getSize() - 1, 1);
                    else if (currentField == 2 && eventTime.getSize() > 0) eventTime.erase(eventTime.getSize() - 1, 1);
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
                            std::string nameStr = eventName;
                            std::string dateStr = eventDate;
                            std::string timeStr = eventTime;
                            outFile << nameStr << " " << dateStr << " " << timeStr << "\n";
                            outFile.close();
                            isSavedReminder = true;
                            reminderWindow.close();

                        }
                    }
                }
                else if (event.text.unicode >= 32 && event.text.unicode != 127)
                {
                    if (currentField == 0) eventName += event.text.unicode;
                    else if (currentField == 1) eventDate += event.text.unicode;
                    else if (currentField == 2) eventTime += event.text.unicode;
                }
            }
        }

        nameText.setString(toRus("Событие: ") + eventName + (currentField == 0 ? "_" : ""));
        dateText.setString(toRus("Дата (ДД.ММ): ") + eventDate + (currentField == 1 ? "_" : ""));
        timeText.setString(toRus("Время (ЧЧ:ММ): ") + eventTime + (currentField == 2 ? "_" : ""));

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
    if (isSavedReminder)
    {
        ShowDialogue(toRus("Я запомнила!"));
    }
}



