#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>

void ShowDialogue(const sf::String& text);
bool IsDialogueVisible();
void HideDialogue();
sf::String GetDialogueText();

int GetEmotion();
void SetEmotion(int emotion);
