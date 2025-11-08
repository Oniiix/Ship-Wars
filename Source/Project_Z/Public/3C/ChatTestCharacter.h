// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputMappingContext.h"
#include "ChatTestCharacter.generated.h"

class AProjetPlayerState;
class UChatTestWidget;

UCLASS()
class PROJECT_Z_API AChatTestCharacter : public ACharacter
{
	GENERATED_BODY()


	FString role = "Client";
	AProjetPlayerState* projetPS;

	//UPROPERTY(EditAnywhere) TObjectPtr<UChatTestWidget> chatWidget = nullptr;

UPROPERTY(EditAnywhere)
TSoftObjectPtr<UInputMappingContext> context = nullptr;

UPROPERTY(EditAnywhere)
TObjectPtr<UInputAction> testChat = nullptr;

bool chatIsOpen = false;
	FTimerHandle timer;
public:
	AChatTestCharacter();
protected:
	virtual void BeginPlay() override;
public:	
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
private:
	void ActualizePlayerState();
	void UseChatInputBox();
	void OpenChatInputBox(TObjectPtr<UChatTestWidget>_widget);
	void SendMessage(TObjectPtr<UChatTestWidget>_widget);
	

};
