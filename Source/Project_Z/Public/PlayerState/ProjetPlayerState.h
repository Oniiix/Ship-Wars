#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "../ProjectGameState.h"
#include "Components/EditableTextBox.h"
#include "Net/UnrealNetwork.h"
#include "ProjetPlayerState.generated.h"

class AChatTestCharacter;

UCLASS()
class PROJECT_Z_API AProjetPlayerState : public APlayerState
{
	GENERATED_BODY()
	UPROPERTY(VisibleAnywhere) TObjectPtr<class AShip> charOwner = nullptr;
	UPROPERTY() TArray<FString> chat;
public:
	void BindToGameTestChatEvent(AProjectGameState* _gs);
	UFUNCTION() FORCEINLINE void AddMessageToChat( FString _message); 
	FORCEINLINE void SetCharOwner(AShip* _player) { charOwner = _player; }
	FORCEINLINE TArray<FString> GetChat()const { return chat; }
};

