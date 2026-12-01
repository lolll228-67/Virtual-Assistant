#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>

void RunCalculator()
{
    sf::RenderWindow calcWindow(sf::VideoMode(400, 500), "Calculator");
    sf::Font font;
    font.loadFromFile("arial.ttf");

    std::string displayStr = "0";
    float result = 0;
    float currentNumber = 0;
    char operation = ' ';
    bool isNewNumber = true;

    sf::Text displayText(displayStr, font, 40);
    displayText.setFillColor(sf::Color::White);
    displayText.setPosition(10.f, 10.f);

    std::string keys[4][4] = 
    {
       { "7", "8", "9", "/" },
       { "4", "5", "6", "*" },
       { "1", "2", "3", "-" },
       { "C", "0", "=", "+" }
    };

    while (calcWindow.isOpen())
    {
        sf::Event event;
        while (calcWindow.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                calcWindow.close();
            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
                calcWindow.close();

            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
            {
                sf::Vector2i mousePos = sf::Mouse::getPosition(calcWindow);

                for (int row = 0; row < 4; row++) 
                {
                    for (int col = 0; col < 4; col++) 
                    {
                        float x = 10.f + col * 95.f;
                        float y = 100.f + row * 90.f;
                        sf::FloatRect btnRect(x, y, 90.f, 80.f);

                        if (btnRect.contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y)))
                        {
                            std::string key = keys[row][col];

                            if (key == "C") 
                            {
                                result = 0; currentNumber = 0; displayStr = "0"; operation = ' ';
                                isNewNumber = true;
                            }
                            else if (key == "=") 
                            {
                                if (operation == '+') result += currentNumber;
                                else if (operation == '-') result -= currentNumber;
                                else if (operation == '*') result *= currentNumber;
                                else if (operation == '/')
                                { 
                                    if (currentNumber != 0) result /= currentNumber; 
                                }

                                displayStr = std::to_string(result);
                                displayStr.erase(displayStr.find_last_not_of('0') + 1, std::string::npos);
                                displayStr.erase(displayStr.find_last_not_of('.') + 1, std::string::npos);
                                isNewNumber = true;
                            }
                            else if (key == "+" || key == "-" || key == "*" || key == "/") 
                            {
                                currentNumber = std::stof(displayStr);
                                operation = key[0];
                                isNewNumber = true;
                            }
                            else
                            {
                                if (isNewNumber)
                                {
                                    displayStr = key;
                                    isNewNumber = false;
                                }
                                else 
                                {
                                    displayStr += key;
                                }
                            }
                        }
                    }
                }
            }
        }

       
        calcWindow.clear(sf::Color(30, 30, 30));

        sf::RectangleShape screen(sf::Vector2f(380.f, 80.f));
        screen.setPosition(10.f, 10.f);
        screen.setFillColor(sf::Color(50, 50, 50));
        calcWindow.draw(screen);

        displayText.setString(displayStr);
        calcWindow.draw(displayText);

        for (int row = 0; row < 4; row++)
        {
            for (int col = 0; col < 4; col++) 
            {
                float x = 10.f + col * 95.f;
                float y = 100.f + row * 90.f;

                sf::RectangleShape button(sf::Vector2f(90.f, 80.f));
                button.setPosition(x, y);
                button.setFillColor(sf::Color(80, 80, 80));
                calcWindow.draw(button);

                sf::Text btnText(keys[row][col], font, 30);
                btnText.setFillColor(sf::Color::White);
                sf::FloatRect textRect = btnText.getLocalBounds();
                btnText.setOrigin(textRect.left + textRect.width / 2.0f, textRect.top + textRect.height / 2.0f);
                btnText.setPosition(x + 45.f, y + 40.f);

                calcWindow.draw(btnText);
            }
        }

        calcWindow.display();
    }
}
   




    
   
    

   

   