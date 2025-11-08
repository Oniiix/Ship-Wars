#include "GUI/ContentListFriends_GUI.h"
#include "../Public/Utils/ProjectUtils.h"



void UContentListFriends_GUI::Bind()
{
	if (returnButton)
		returnButton->OnClicked.AddDynamic( this, &UContentListFriends_GUI::Return);

	GetWorld()->GetTimerManager().SetTimer(refreshList, this, &UContentListFriends_GUI::UpdateUI, updateInterval, true);
}

void UContentListFriends_GUI::UpdateUI()
{
	//TODO  add friends list
	friendsContainer->ClearChildren();
	//TODO for each friend in list 
	//friendsContainer->AddChild();
}

void UContentListFriends_GUI::Return()
{

}
