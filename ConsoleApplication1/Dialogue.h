#pragma once
#include <SFML/Graphics.hpp>

void ShowDialogue(const sf::String& text);
bool IsDialogueVisible();
void HideDialogue();
sf::String GetDialogueText();