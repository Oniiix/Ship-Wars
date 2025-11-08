#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "Utils/ProjectUtils.h"
#include "ProjectGameInstance.generated.h"

UCLASS()
class PROJECT_Z_API UProjectGameInstance : public UGameInstance
{
	GENERATED_BODY()
	TArray<FString> chat;

public:
	FORCEINLINE TArray<FString> GetChat() { return chat; }
	FORCEINLINE void AddMessageToChat(FString _message)
	{
		LOG_C_T("Add MessageInGS", Green, 60);
		chat.Add(_message);
	}
	FORCEINLINE void ClearChat() { chat.Empty(); }
};
