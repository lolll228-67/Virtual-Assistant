#include "Dialogue.h"

sf::String dialogueText = "";
bool isDialogueVisible = false;
sf::Clock dialogueClock;

void ShowDialogue(const sf::String& text)
{
	dialogueText = text;
	isDialogueVisible = true;
	dialogueClock.restart();
}
bool IsDialogueVisible()
{
	return isDialogueVisible;
}

void HideDialogue()
{
	isDialogueVisible = false;
}

sf::String GetDialogueText()
{
	return dialogueText;
}

int currentEmotion = 0; 
int GetEmotion() 
{
	return currentEmotion;
}

void SetEmotion(int emotion) 
{
	currentEmotion = emotion;
}
		
		

		
	
