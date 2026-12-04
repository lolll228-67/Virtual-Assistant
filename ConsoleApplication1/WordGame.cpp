#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <random>

struct WordPair
{
    sf::String english;
    sf::String russian;
};

void RunWordGame()
{
    sf::RenderWindow gameWindow(sf::VideoMode(600, 500), "Word Game");
    sf::Font font;
    if (!font.loadFromFile("arial.ttf"))
    {
        std::cout << "Ошибка шрифта в игре!" << std::endl;
    }
