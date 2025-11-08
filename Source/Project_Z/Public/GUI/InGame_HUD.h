// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GUI/Base_HUD.h"
#include "GUI/InGame_GUI.h"
#include "GUI/ChatEntry_GUI.h"
#include "Test/ChatTestWidget.h"
#include "GUI/Chat_GUI.h"

 
#include "InGame_HUD.generated.h"

/**
 * 
 */
UCLASS()
class PROJECT_Z_API AInGame_HUD : public ABase_HUD
{
	GENERATED_BODY()
private:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess))
		TSubclassOf<UInGame_GUI> inGameUiRef = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess))
		TSubclassOf<UChat_GUI> chatUiRef = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess))
		TSubclassOf<UChatEntry_GUI> chatEntryUiRef = nullptr;
		// Replace chatEntryUiRef by chatTestWidgetRef
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess))
		TSubclassOf<UChatTestWidget> chatTestWidgetRef = nullptr;
	

	TObjectPtr<AShip> myCharacter = nullptr;
	TObjectPtr<UInGame_GUI> inGameUi = nullptr;
	TObjectPtr<UChat_GUI> chatUi = nullptr;
	UChatTestWidget* chatTestWidget = nullptr;

	TArray<FString> chat;
	FTimerHandle updateChat;
	UPROPERTY(EditAnywhere) float duration = 5;
	bool firstUpdateTest = false;

	//Les UI apparaissent avant le PlayerController (joueur) ducoup ne s'affiche pas
	FTimerHandle timerInitUI;


protected:
	//Appel dans BeginPlay
	void InitUI()override;
	//Appel dans InitUI
	UFUNCTION() void Init();
public:
	FORCEINLINE TObjectPtr<UChatTestWidget> GetChatTestWidget()const { return chatTestWidget; }
	FORCEINLINE TObjectPtr<AShip> GetMyCharacter()const { return myCharacter; }
	UFUNCTION() void UpdateChat();
	UFUNCTION() void Create(FString _name);
};
