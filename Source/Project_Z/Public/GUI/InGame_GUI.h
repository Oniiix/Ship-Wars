// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

#include "OnlineManager/OnlineManagerSubsystem.h"
#include <Components/ProgressBar.h>
#include "3C/Ship.h"

#include "GUI/Base_UserWidget.h"
#include "InGame_GUI.generated.h"

/**
 * 
 */
UCLASS()
class PROJECT_Z_API UInGame_GUI : public UBase_UserWidget
{
	GENERATED_BODY()
	
	UPROPERTY() TObjectPtr<AShip> myCharacter = nullptr; 
	//UPROPERTY() TObjectPtr<UOnlineManagerSubsystem> managerSubsystem = nullptr; TODO sub to recup id et si client ou serveur

	UPROPERTY(BlueprintReadWrite, meta = (AllowPrivateAccess, BindWidget))
		TObjectPtr<UProgressBar> lifeProgressBar = nullptr;
	UPROPERTY(BlueprintReadWrite, meta = (AllowPrivateAccess, BindWidget))
		TObjectPtr<UTextBlock> txtHealth = nullptr;

	UPROPERTY(BlueprintReadWrite, meta = (AllowPrivateAccess, BindWidget))
		TObjectPtr<UImage> iconeServer = nullptr;

	UPROPERTY(BlueprintReadWrite, meta = (AllowPrivateAccess, BindWidget))
		TObjectPtr<UTextBlock> txtIP = nullptr;
	FTimerHandle timerInitUI;
	float maxhealth;
	virtual void Bind() override;
private:
	UFUNCTION() void InitBar();
public:
	FORCEINLINE TObjectPtr<UProgressBar>LifeProgressBar() const { return lifeProgressBar; }
	UFUNCTION() void UpdateHealthUI();
};
