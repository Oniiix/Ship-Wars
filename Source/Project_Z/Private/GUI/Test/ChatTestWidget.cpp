#include "GUI/Test/ChatTestWidget.h"
#include "GUI/InGame_HUD.h"

void UChatTestWidget::NativeConstruct()
{
	Super::NativeConstruct();
	chatInputBox->OnTextCommitted.AddDynamic(this, &UChatTestWidget::CloseChat);
}

void UChatTestWidget::CloseChat(const FText& InText, ETextCommit::Type InCommitType)
{
	owner->GetMyCharacter()->SendMessage(this);
}
