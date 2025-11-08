#include "PlayerState/ProjetPlayerState.h"
#include "3C/Ship.h"
#include "Utils/ProjectUtils.h"


void AProjetPlayerState::BindToGameTestChatEvent(AProjectGameState* _gs)
{
	_gs->GetOnReceiveMessage().AddDynamic(this, &AProjetPlayerState::AddMessageToChat);
	LOG_C_T("[AProjetPlayerState/BindToGameTestChatEvent] Binded!",Green,10);
}

void AProjetPlayerState::AddMessageToChat(FString _message)
{
	LOG_C_T("[AProjetPlayerState/AddMessageToChat] -> Chat Message: "  + _message + " Added ! ",Green,10);
	chat.Add(_message);
}
