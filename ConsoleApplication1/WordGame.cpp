#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <random>
#include "Dialogue.h"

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
while (gameWindow.isOpen())
{
    sf::Event event;
    while (gameWindow.pollEvent(event))
    {
        if (event.type == sf::Event::Closed)
            gameWindow.close();
        if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
            gameWindow.close();

        if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
        {
            sf::Vector2i mousePos = sf::Mouse::getPosition(gameWindow);
            sf::Vector2f mousePosF(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y));

            if (!answered) {
                for (int i = 0; i < 3; i++) {
                    if (answerButtons[i].getGlobalBounds().contains(mousePosF)) 
                    {
                        answered = true;

                        if (i == correctAnswerIndex) 
                        {
                            answerButtons[i].setFillColor(sf::Color::Green);
                            ShowDialogue(L"Неплохо");
                            SetEmotion(2);
                        }
                        else 
                        {
                            answerButtons[i].setFillColor(sf::Color::Red);
                            answerButtons[correctAnswerIndex].setFillColor(sf::Color::Green);
                            ShowDialogue(L"Попробуй еще раз");
                            SetEmotion(3);
                        }
                    }
                }
            }
            else {
                answered = false;
                for (int i = 0; i < 3; i++) answerButtons[i].setFillColor(sf::Color(60, 60, 60));
                generateQuestion();
            }
        }
    }

    englishText.setString(dictionary[currentWordIndex].english);
    sf::FloatRect engBounds = englishText.getLocalBounds();
    englishText.setOrigin(engBounds.left + engBounds.width / 2.0f, engBounds.top + engBounds.height / 2.0f);
    englishText.setPosition(300.f, 100.f);

    for (int i = 0; i < 3; i++) {
        answerTexts[i].setString(options[i]);
        sf::FloatRect textBounds = answerTexts[i].getLocalBounds();
        answerTexts[i].setOrigin(textBounds.left + textBounds.width / 2.0f, textBounds.top + textBounds.height / 2.0f);
        answerTexts[i].setPosition(300.f, 230.f + i * 80.f);
    }

    gameWindow.clear(sf::Color(40, 40, 40));
    gameWindow.draw(englishText);

    for (int i = 0; i < 3; i++) {
        gameWindow.draw(answerButtons[i]);
        gameWindow.draw(answerTexts[i]);
    }

    gameWindow.display();
}
}


