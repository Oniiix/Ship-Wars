#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/EditableTextBox.h"
#include "ChatTestWidget.generated.h"

UCLASS()
class PROJECT_Z_API UChatTestWidget : public UUserWidget
{
	GENERATED_BODY()
	UPROPERTY() TObjectPtr<class AInGame_HUD> owner = nullptr;
	UPROPERTY(meta = (BindWidget)) TObjectPtr<UEditableTextBox> chatInputBox;

public:
	FORCEINLINE void SetOwner(TObjectPtr<AInGame_HUD> _owner) { owner = _owner; }
	FORCEINLINE TObjectPtr<UEditableTextBox> GetChatInputBox()const { return chatInputBox; }
	UFUNCTION() void CloseChat(const FText& InText, ETextCommit::Type InCommitType);
private:
	void NativeConstruct();
};
