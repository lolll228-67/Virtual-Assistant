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
	
	
		
		

		
	
