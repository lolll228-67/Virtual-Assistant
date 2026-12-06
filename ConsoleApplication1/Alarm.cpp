#include <SFML/Graphics.hpp>
#include <iostream>
#include <fstream>
#include <string>
#include <ctime>

void RunReminders()
{
    sf::RenderWindow reminderWindow(sf::VideoMode(400, 300), "Reminders");

    while (reminderWindow.isOpen())
    {
        sf::Event event;
        while (reminderWindow.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                reminderWindow.close();
        }
        reminderWindow.clear(sf::Color(40, 40, 40));
        reminderWindow.display();
    }
}



