#include "Dialogue.h"

sf::String dialogueText = "";
bool isDialogueVisible = false;

void ShowDialogue(const sf::String& text)
{
	dialogueText = text;
	isDialogueVisible = true;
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
	
	
		
		

		
	
