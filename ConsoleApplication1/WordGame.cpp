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

    std::mt19937 gen(static_cast<unsigned>(time(0)));
    int currentWordIndex = 0;
    int correctAnswerIndex = 0;
    std::vector<sf::String> options;

    auto generateQuestion = [&]() {
        std::uniform_int_distribution<> distrDict(0, dictionary.size() - 1);
        std::uniform_int_distribution<> distrBag(0, russianBag.size() - 1);

        currentWordIndex = distrDict(gen);

        options.clear();
        options.push_back(dictionary[currentWordIndex].russian);

        while (options.size() < 3) {
            int r = distrBag(gen);
            sf::String wrongWord = russianBag[r];

            bool isDuplicate = false;
            for (const auto& opt : options) {
                if (opt == wrongWord) isDuplicate = true;
            }

            if (!isDuplicate) {
                options.push_back(wrongWord);
            }
        }

        std::shuffle(options.begin(), options.end(), gen);

        for (int i = 0; i < 3; i++) {
            if (options[i] == dictionary[currentWordIndex].russian) {
                correctAnswerIndex = i;
                break;
            }
        }
        };

    generateQuestion();

sf::Text englishText;
englishText.setFont(font);
englishText.setCharacterSize(50);
englishText.setFillColor(sf::Color::White);

sf::RectangleShape answerButtons[3];
sf::Text answerTexts[3];

for (int i = 0; i < 3; i++) {
    answerButtons[i].setSize(sf::Vector2f(400.f, 60.f));
    answerButtons[i].setPosition(100.f, 200.f + i * 80.f);
    answerButtons[i].setFillColor(sf::Color(60, 60, 60));
    answerButtons[i].setOutlineThickness(2.f);
    answerButtons[i].setOutlineColor(sf::Color::Black);

    answerTexts[i].setFont(font);
    answerTexts[i].setCharacterSize(30);
    answerTexts[i].setFillColor(sf::Color::White);
}

bool answered = false;
