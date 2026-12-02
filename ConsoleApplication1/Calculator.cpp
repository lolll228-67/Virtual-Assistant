#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
#include <vector>
#include <cmath>

void RunCalculator()
{
    sf::RenderWindow calcWindow(sf::VideoMode(400, 700), "Calculator");
    sf::Font font;
    font.loadFromFile("arial.ttf");

    std::string displayStr = "0";
    float result = 0;
    float currentNumber = 0;
    char operation = ' ';
    bool isNewNumber = true;

    sf::Text displayText(displayStr, font, 60);
    displayText.setFillColor(sf::Color::White);
    
    struct Button
    {
        sf::CircleShape shape;
        sf::Text text;
        std::string value;
    };

    std::vector<Button> buttons;

    std::string keys[5][4] = 
    {
       { "C", "X", "%", "/" },
       { "7", "8", "9", "*" },
       { "4", "5", "6", "-" },
       { "1", "2", "3", "+" },
       { "=)", "0", ",", "=" }
    };

    float startX = 40.f;
    float startY = 270.f;
    float btnRadius = 40.f;
    float spacing = 85.f;

    for (int row = 0; row < 5; row++)
    {
        for (int col = 0; col < 4; col++)
        {
            Button btn;
            btn.value = keys[row][col];
            btn.shape.setRadius(btnRadius);
            float xPos = startX + col * spacing;
            float yPos = startY + row * spacing;
            btn.shape.setPosition(xPos, yPos);

            if (btn.value == "=")
            {
                btn.shape.setFillColor(sf::Color(30, 150, 120));
            }
            else if (btn.value == "C" || btn.value == "X")
            {
                btn.shape.setFillColor(sf::Color(50, 50, 50));
            }
            else if (btn.value == "+" || btn.value == "-" || btn.value == "*" || btn.value == "/")
            {
                btn.shape.setFillColor(sf::Color(60, 60, 60));
            }
            else
            {
                btn.shape.setFillColor(sf::Color(40, 40, 40));
            }

            btn.text.setFont(font);
            btn.text.setString(btn.value);
            btn.text.setCharacterSize(24);

            if (btn.value == "C" || btn.value == "X")
            {
                btn.text.setFillColor(sf::Color(255, 100, 100));
            }
            else
            {
                btn.text.setFillColor(sf::Color::White);
            }

            sf::FloatRect textBounds = btn.text.getLocalBounds();
            btn.text.setOrigin(textBounds.left + textBounds.width / 2.0f, textBounds.top + textBounds.height / 2.0f);
            btn.text.setPosition(btn.shape.getPosition().x + btnRadius, btn.shape.getPosition().y + btnRadius - 5.f);

            buttons.push_back(btn);
        }
    }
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
                sf::Vector2f mousePosF(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y));

                for (auto& btn : buttons)
                {
                    if (btn.shape.getGlobalBounds().contains(mousePosF.x, mousePosF.y))
                    {
                        std::string key = btn.value;

                        if (key == "C") {
                            result = 0; currentNumber = 0; displayStr = "0"; operation = ' ';
                            isNewNumber = true;
                        }
                        else if (key == "X") 
                        {
                            if (displayStr.length() > 1) displayStr.pop_back();
                            else displayStr = "0";
                        }
                        else if (key == "%") 
                        {
                            if (!displayStr.empty()) 
                            {
                                float val = std::stof(displayStr);
                                val = val / 100.0f;
                                displayStr = std::to_string(val);
                                displayStr.erase(displayStr.find_last_not_of('0') + 1, std::string::npos);
                                if (displayStr.back() == '.') displayStr.pop_back();
                            }
                        }
                        else if (key == "=") 
                        {
                            if (operation != ' ' && !isNewNumber)
                            {
                                float secondNumber = std::stof(displayStr);
                                if (operation == '+') result = currentNumber + secondNumber;
                                else if (operation == '-') result = currentNumber - secondNumber;
                                else if (operation == '*') result = currentNumber * secondNumber;
                                else if (operation == '/')
                                {
                                    if (secondNumber != 0) result = currentNumber / secondNumber;
                                    else result = 0;
                                }

                                displayStr = std::to_string(result);
                                displayStr.erase(displayStr.find_last_not_of('0') + 1, std::string::npos);
                                if (displayStr.back() == '.') displayStr.pop_back();

                                isNewNumber = true;
                                operation = ' ';
                            }
                        }
                        else if (key == "+" || key == "-" || key == "*" || key == "/")
                        {
                            if (!isNewNumber)
                            {
                                currentNumber = std::stof(displayStr);
                                operation = key[0];
                                isNewNumber = true;
                                displayStr = "";
                            }
                        }
                        else if (key == "=)") 
                        {
                            displayStr = "xexe";
                            isNewNumber = true;
                        }
                        else if (key == ",")
                        {
                            if (isNewNumber) 
                            {
                                displayStr = "0.";
                                isNewNumber = false;
                            }
                            else if (displayStr.find('.') == std::string::npos)
                            {
                                displayStr += ".";
                            }
                        }
                        else {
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

        calcWindow.clear(sf::Color(20, 20, 20)); 

        displayText.setString(displayStr);
        sf::FloatRect textBounds = displayText.getLocalBounds();
        displayText.setPosition(380.f - textBounds.width, 150.f);
        calcWindow.draw(displayText);

        for (const auto& btn : buttons)
        {
            calcWindow.draw(btn.shape);
            calcWindow.draw(btn.text);
        }

        calcWindow.display();
    }
}



    
   
    

   

   