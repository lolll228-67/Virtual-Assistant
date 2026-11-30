// ConsoleApplication1.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//
#include <SFML/Graphics.hpp>
#include <Windows.h>
#include <iostream>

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
    girlSprite.setPosition(50.f, 50.f);

    bool showMenu = false;
    sf::Font font;
    if (!font.loadFromFile("arial.ttf"))
    {
        std::cout << "Ошибка: шрифт arial.ttf не найден!" << std::endl;
    }

    bool isHovered = false;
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
            sf::Vector2i clickPos = sf::Mouse::getPosition(window);
            if (girlSprite.getGlobalBounds().contains(static_cast<float>(clickPos.x), static_cast<float>(clickPos.y)))
            {
                showMenu = !showMenu;
            }
            else
            {
                showMenu = false;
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
        window.display();
    }
    return 0;

}

