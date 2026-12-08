// ConsoleApplication1.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//
#include <SFML/Graphics.hpp>
#include <Windows.h>
#include <iostream>
#include "Dialogue.h"

void RunCalculator();
void RunWordGame();
void RunNotes();
void RunReminders();

int main()
{
    setlocale(LC_ALL, "Russian");
    const unsigned int width = 500;
    const unsigned int height = 500;
    sf::RenderWindow window(sf::VideoMode(width, height), "My Assistant", sf::Style::None);
    window.setFramerateLimit(60);
    HWND hwnd = window.getSystemHandle();
    if (hwnd)
    {
        LONG exStyle = GetWindowLong(hwnd, GWL_EXSTYLE);
        SetWindowLong(hwnd, GWL_EXSTYLE, exStyle | WS_EX_LAYERED | WS_EX_TOOLWINDOW);
        SetLayeredWindowAttributes(hwnd, RGB(255, 0, 255), 0, LWA_COLORKEY);
        RECT workArea{};
        SystemParametersInfo(SPI_GETWORKAREA, 0, &workArea, 0);
        int posX = workArea.right - static_cast<int>(width);
        int posY = workArea.bottom - static_cast<int>(height);
        SetWindowPos(hwnd, HWND_TOPMOST, posX, posY, static_cast<int>(width), static_cast<int>(height), SWP_SHOWWINDOW);
    }
    sf::Texture textureOpen, textureClosed;
    if (!textureOpen.loadFromFile("girl_open.png"))
    {
        std::cout << "ОШИБКА: Не удалось загрузить girl_open.png!\n";
        return -1;
    }

    if (!textureClosed.loadFromFile("girl_closed.png"))
    {
        std::cout << "ОШИБКА: Не удалось загрузить girl_closed.png!\n";
        return -1;
    }
    sf::Sprite girlSprite(textureOpen);
    girlSprite.setScale(0.2f, 0.2f);
    girlSprite.setPosition(150.f, 150.f);

    bool showMenu = false;
    sf::Font font;
    if (!font.loadFromFile("arial.ttf"))
    {
        std::cout << "Ошибка: шрифт arial.ttf не найден!" << std::endl;
    }

    bool isHovered = false;

    sf::Clock clickTimer;

    sf::RectangleShape bubbleBody(sf::Vector2f(360.f, 60.f));
    bubbleBody.setFillColor(sf::Color::White);
    bubbleBody.setPosition(70.f, 60.f);
    bubbleBody.setOutlineThickness(2.f);
    bubbleBody.setOutlineColor(sf::Color::Black);

    sf::ConvexShape bubbleTail;
    bubbleTail.setPointCount(3);
    bubbleTail.setPoint(0, sf::Vector2f(0.f, 0.f));
    bubbleTail.setPoint(1, sf::Vector2f(30.f, 0.f));
    bubbleTail.setPoint(2, sf::Vector2f(10.f, 25.f));
    bubbleTail.setFillColor(sf::Color::White);
    bubbleTail.setOutlineThickness(2.f);
    bubbleTail.setOutlineColor(sf::Color::Black);
    bubbleTail.setPosition(320.f, 120.f);

    sf::Text bubbleText;
    bubbleText.setFont(font);
    bubbleText.setCharacterSize(16);
    bubbleText.setFillColor(sf::Color::Black);
    bubbleText.setPosition(85.f, 80.f);

    ShowDialogue(L"Здравствуй, я виртуальный ассистент!");
   
    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
        }
        if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
        {
            window.close();
        }

        if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
        {
            if (IsDialogueVisible())
            {
                if
                    (clickTimer.getElapsedTime().asMilliseconds() > 200)
                {
                    HideDialogue();
                }
              
            }

            if (clickTimer.getElapsedTime().asMilliseconds() > 200)
            {
                clickTimer.restart();

                sf::Vector2i clickPos = sf::Mouse::getPosition(window);
                sf::Vector2f clickPosF(static_cast<float>(clickPos.x), static_cast<float>(clickPos.y));

                if (showMenu)
                {
                    float menuX = girlSprite.getPosition().x - 80.f;
                    float menuY = girlSprite.getPosition().y - 40.f;
                    float btnWidth = 150.f;
                    float btnHeight = 40.f;

                    sf::FloatRect btnCalcRect(menuX, menuY, btnWidth, btnHeight);
                    if (btnCalcRect.contains(clickPosF))
                    {
                        HideDialogue();
                        ShowDialogue(L"Что ты хочешь посчитать?");
                        window.clear(sf::Color(255, 0, 255, 255));
                        window.draw(girlSprite);
                        if (IsDialogueVisible())
                        {
                            bubbleText.setString(GetDialogueText());
                            window.draw(bubbleTail);
                            window.draw(bubbleBody);
                            window.draw(bubbleText);
                        }
                        window.display();
                        sf::sleep(sf::seconds(1.0f));
                        RunCalculator();
                        continue;
                    }

                    sf::FloatRect btnGameRect(menuX, menuY + 45.f, btnWidth, btnHeight);
                    if (btnGameRect.contains(clickPosF))
                    {
                        showMenu = false;
                        RunWordGame();
                        continue;
                    }

                    sf::FloatRect btnNotesRect(menuX, menuY + 90.f, btnWidth, btnHeight);
                    if (btnNotesRect.contains(clickPosF))
                    {
                        showMenu = false;
                        RunNotes();
                        continue;
                    }

                    sf::FloatRect btnRemindersRect(menuX, menuY + 135.f, btnWidth, btnHeight);
                    if (btnRemindersRect.contains(clickPosF))
                    {
                        showMenu = false;
                        RunReminders();
                        continue;
                    }


                    sf::FloatRect btnCloseRect(menuX, menuY + 180.f, btnWidth, btnHeight);
                    if (btnCloseRect.contains(clickPosF)) 
                    {
                        showMenu = false;
                        continue;
                    }
                }
                else
                {
                    if (girlSprite.getGlobalBounds().contains(clickPosF))
                    {
                        showMenu = true;
                        ShowDialogue(L"Что ты хочешь сделать?");
                    }
                }
            }
        }
        sf::Vector2i mousePos = sf::Mouse::getPosition(window);
        bool nowHovered = girlSprite.getGlobalBounds().contains
        (
            static_cast<float>(mousePos.x),
            static_cast<float>(mousePos.y)
        );
        if (nowHovered && !isHovered)
        {
            isHovered = true;
            girlSprite.setTexture(textureClosed);
        }
        else
         if (!nowHovered && isHovered)
            {
                isHovered = false;
                girlSprite.setTexture(textureOpen);
            }
        
        window.clear(sf::Color(255, 0, 255, 255));
        window.draw(girlSprite);
        if (showMenu)
        {
            float menuX = girlSprite.getPosition().x - 80.f;
            float menuY = girlSprite.getPosition().y - 40.f;

            
            sf::RectangleShape btnCalc(sf::Vector2f(150.f, 40.f));
            btnCalc.setPosition(menuX, menuY);
            btnCalc.setFillColor(sf::Color(50, 50, 50, 255));
            window.draw(btnCalc);

            sf::Text calcText(L"Калькулятор", font, 18);
            calcText.setFillColor(sf::Color::White);
            calcText.setPosition(menuX + 15.f, menuY + 10.f);
            window.draw(calcText);

            sf::RectangleShape btnGame(sf::Vector2f(150.f, 40.f));
            btnGame.setPosition(menuX, menuY + 45.f);
            btnGame.setFillColor(sf::Color(50, 50, 50, 255));
            window.draw(btnGame);


            sf::Text gameText(L"Мини-игра", font, 18);
            gameText.setFillColor(sf::Color::White);
            gameText.setPosition(menuX + 15.f, menuY + 55.f);
            window.draw(gameText);

           
            sf::RectangleShape btnNotes(sf::Vector2f(150.f, 40.f));
            btnNotes.setPosition(menuX, menuY + 90.f);
            btnNotes.setFillColor(sf::Color(50, 50, 50, 255));
            window.draw(btnNotes);


            sf::Text notesText(L"Заметки", font, 18);
            notesText.setFillColor(sf::Color::White);
            notesText.setPosition(menuX + 15.f, menuY + 100.f);
            window.draw(notesText);

            

            sf::RectangleShape btnReminders(sf::Vector2f(150.f, 40.f));
            btnReminders.setPosition(menuX, menuY + 135.f);
            btnReminders.setFillColor(sf::Color(50, 50, 50, 255));
            window.draw(btnReminders);

            sf::Text remindersText(L"Напоминания", font, 18);
            remindersText.setFillColor(sf::Color::White);
            remindersText.setPosition(menuX + 15.f, menuY + 145.f);
            window.draw(remindersText);

            sf::RectangleShape btnClose(sf::Vector2f(150.f, 40.f));
            btnClose.setPosition(menuX, menuY + 180.f);
            btnClose.setFillColor(sf::Color(50, 50, 50, 255));
            window.draw(btnClose);

            sf::Text closeText(L"Закрыть", font, 18);
            closeText.setFillColor(sf::Color::White);
            closeText.setPosition(menuX + 15.f, menuY + 190.f);
            window.draw(closeText);
        }

        if (IsDialogueVisible()) 
        {
            bubbleText.setString(GetDialogueText());
            window.draw(bubbleTail);
            window.draw(bubbleBody);
            window.draw(bubbleText);
        }


        window.display();
    }
    return 0;

}

