

#include "GUI/MainMenu_GUI.h"
#include <Kismet/GameplayStatics.h>
#include "Kismet/KismetSystemLibrary.h"
#include "Utils/ProjectUtils.h"


void UMainMenu_GUI::Bind()
{
	GetWorld()->GetFirstPlayerController()->SetInputMode(FInputModeUIOnly::FInputModeUIOnly());

	onlineManager = Cast<UOnlineManagerSubsystem>(GetGameInstance()->GetSubsystem<UOnlineManagerSubsystem>());
	

	if (createButton)
		createButton->OnClicked.AddDynamic(this, &UMainMenu_GUI::CreateButton);

	if (joinButton)
		joinButton->OnClicked.AddDynamic(this, &UMainMenu_GUI::JoinButton);

	if (listFriendsButton)
		listFriendsButton->OnClicked.AddDynamic(this, &UMainMenu_GUI::ListFriendsButton);
	
	if (quitButton)
		quitButton->OnClicked.AddDynamic(this, &UMainMenu_GUI::QuitButton);


}

void UMainMenu_GUI::CreateButton()
{
	if (onlineManager)
		onlineManager->CreateServer();
}

void UMainMenu_GUI::JoinButton()
{
	if (onlineManager)
		onlineManager->FindServer();
}

void UMainMenu_GUI::ListFriendsButton()
{
	SetVisibility(ESlateVisibility::Hidden);
	
}

void UMainMenu_GUI::QuitButton()
{
	if (!IsInViewport())
		return;
	UKismetSystemLibrary::QuitGame(GetWorld(), GetWorld()->GetFirstPlayerController(), EQuitPreference::Quit, true);
}
