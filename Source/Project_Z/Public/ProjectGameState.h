// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameState.h"
#include "Net/UnrealNetwork.h"
#include "Utils/ProjectUtils.h"
#include "ProjectGameState.generated.h"


UCLASS()
class PROJECT_Z_API AProjectGameState : public AGameStateBase
{
	GENERATED_BODY()
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnReceiveMessage, FString, message);
	UPROPERTY()
	FOnReceiveMessage onReceiveMessage;

public:
	FORCEINLINE FOnReceiveMessage& GetOnReceiveMessage() { return onReceiveMessage; }
	UFUNCTION(NetMulticast, Unreliable)void MulticastRPC_SendMessage(const FString& _message);
};
