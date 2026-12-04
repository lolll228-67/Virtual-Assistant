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
    std::vector<WordPair> dictionary;
    std::ifstream file("words.txt");
    std::string eng, rus;

    if (file.is_open())
    {
        while (file >> eng >> rus)
        {
            bool isEngValid = true;
            for (char c : eng) {
                if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'))) {
                    isEngValid = false;
                    break;
                }
            }

            if (isEngValid) {
                sf::String sfEng = sf::String::fromUtf8(eng.begin(), eng.end());
                sf::String sfRus = sf::String::fromUtf8(rus.begin(), rus.end());
                dictionary.push_back({ sfEng, sfRus });
            }
        }
        file.close();
    }

    std::vector<sf::String> russianBag;
    std::ifstream fileRus("russian_only.txt");
    std::string rusWord;

    if (fileRus.is_open())
    {
        while (fileRus >> rusWord)
        {
            bool isRusValid = true;
            for (char c : rusWord) {
                if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) {
                    isRusValid = false;
                    break;
                }
            }

            if (isRusValid) {
                russianBag.push_back(sf::String::fromUtf8(rusWord.begin(), rusWord.end()));
            }
        }
        fileRus.close();
    }

    if (dictionary.empty() || russianBag.empty())
    {
        std::cout << "Ошибка: файлы words.txt или russian_only.txt не найдены/пусты!" << std::endl;
        return;
    }

