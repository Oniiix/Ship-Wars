#include "GUI/InGame_GUI.h"
#include "OnlineManager/OnlineManagerSubsystem.h"
#include "../Public/Utils/ProjectUtils.h"


void UInGame_GUI::Bind()
{
	
	lifeProgressBar->SetBarFillStyle(EProgressBarFillStyle::Scale);
	lifeProgressBar->SetBarFillType(EProgressBarFillType::LeftToRight);
	
	InitBar();
}



void UInGame_GUI::InitBar()
{
	
	 UOnlineManagerSubsystem* _OMS = Cast<UOnlineManagerSubsystem>(GetGameInstance()->GetSubsystem<UOnlineManagerSubsystem>());
	 if (_OMS)
		 LOG("I HAVE Sub System!")
		 
	 const FString  _textIP = FString::FromInt(_OMS->GetGameInstance()->GetUniqueID());
	
	 const FString  _textSessionName = _OMS->GetSessionName().ToString();
	 txtIP->SetText(FText::FromString("IP: "+ _textIP+ " Session Name: "+ _textSessionName));
		 

	//Know if player client or server
	if (IsServerForOnlineSubsystems(GetWorld()->GetFName()))
		iconeServer->SetColorAndOpacity(FLinearColor::Green);
	else
		iconeServer->SetColorAndOpacity(FLinearColor::Red);

	myCharacter = Cast<AShip>(GetWorld()->GetFirstPlayerController()->GetPawn());
	if (!myCharacter)
	{
		LOG_C_T("UInGame_GUI: character nullptr:", Red, 10);
		return;
	}
	

	myCharacter->OnUpdateLife().AddDynamic(this, &UInGame_GUI::UpdateHealthUI);
	lifeProgressBar->SetPercent(100);
	maxhealth = myCharacter->GetLife();
	const FString  _textHealth = FString::SanitizeFloat(myCharacter->GetLife());
	txtHealth->SetText(FText::FromString(_textHealth));

	GetWorld()->GetTimerManager().ClearTimer(timerInitUI);
}

void UInGame_GUI::UpdateHealthUI()
{
	if (!myCharacter)
		return;


	const float _pecent = myCharacter->GetLife() / maxhealth;
	lifeProgressBar->SetPercent(_pecent);
	const FString  _textHealth = FString::SanitizeFloat(myCharacter->GetLife());
	txtHealth->SetText(FText::FromString(_textHealth));
}
