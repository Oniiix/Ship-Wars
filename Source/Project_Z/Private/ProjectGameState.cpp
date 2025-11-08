#include "ProjectGameState.h"
#include "Utils/ProjectUtils.h"

void AProjectGameState::MulticastRPC_SendMessage_Implementation(const FString& _message)
{
	onReceiveMessage.Broadcast(_message);
	LOG_C_T("[AProjectGameState/MulticastRPC_SendMessage_Implementation] -> message Broadcasted !", Yellow, 10);
}
