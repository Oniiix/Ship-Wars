#include "3C/ChatTestCharacter.h"
#include "GameFramework/PlayerState.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "PlayerState/ProjetPlayerState.h"
#include "GUI/Test/ChatTestWidget.h"
#include "GUI/InGame_HUD.h"
#include "Utils/ProjectUtils.h"

AChatTestCharacter::AChatTestCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

}

void AChatTestCharacter::BeginPlay()
{
	Super::BeginPlay();
	GetWorldTimerManager().SetTimer(timer, this, &AChatTestCharacter::ActualizePlayerState, 1);
	APlayerController* _player = GetWorld()->GetFirstPlayerController();
	UEnhancedInputLocalPlayerSubsystem* _subsystem = ULocalPlayer::GetSubsystem< UEnhancedInputLocalPlayerSubsystem>(_player->GetLocalPlayer());
	_subsystem->ClearAllMappings();
	_subsystem->AddMappingContext(context.LoadSynchronous(), 0);

}

void AChatTestCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AChatTestCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	UEnhancedInputComponent* _input = Cast< UEnhancedInputComponent>(PlayerInputComponent);
	_input->BindAction(testChat, ETriggerEvent::Started, this, &AChatTestCharacter::UseChatInputBox);
}

void AChatTestCharacter::ActualizePlayerState()
{
	projetPS = GetPlayerState<AProjetPlayerState>();
	if (!projetPS)
	{
		LOG_C_T("[ChatTestChar/ActualizePlayerState] -> projetPS is null", Red, 5);
		return;
	}
	LOG_C_T("[ChatTestChar/ActualizePlayerState] -> projetPS casted !", Green, 5);
	if (HasAuthority())
	{
		role = "Server";
		LOG_C_T("[ChatTestChar/ActualizePlayerState] -> Serveur!", Yellow, 5);
		LOG_C_T(this->GetName(), White, 50);
	}
}

void AChatTestCharacter::UseChatInputBox()
{
	GET_INGAME_HUD(LOG("[AChatTestCharacter/SendMessage] -> HUD Cast failed!"), _hud);
	TObjectPtr<UChatTestWidget> _widget = _hud->GetChatTestWidget();
	if (!chatIsOpen)
		OpenChatInputBox(_widget);
	else
		SendMessage(_widget);

	//if (HasAuthority())
	//{
	//	LOG("Je suis la")
	//	projetPS->MulticastRPC_Chat(role + ": " + this->GetName());
	//}
	//else
	//	projetPS->ServerRPC_Chat(role + ": " + this->GetName());

}

void AChatTestCharacter::OpenChatInputBox(TObjectPtr<UChatTestWidget> _widget)
{
	chatIsOpen = true;
	_widget->SetVisibility(ESlateVisibility::Visible);
	_widget->GetChatInputBox()->SetFocus();
}

void AChatTestCharacter::SendMessage(TObjectPtr<UChatTestWidget>_widget)
{
	//FString _message = _widget->GetChatInputBox()->GetText().ToString();
	//if (_message == "")
	//	_widget->SetVisibility(ESlateVisibility::Hidden);
	//else
	//	if (HasAuthority())
	//		{
	//			LOG("Je suis la")
	//			projetPS->MulticastRPC_Chat(_message);
	//		}
	//		else
	//			projetPS->ServerRPC_Chat(_message);
	chatIsOpen = false;
}

