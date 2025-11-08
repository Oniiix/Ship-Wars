// Fill out your copyright notice in the Description page of Project Settings.


#include "3C/Ship.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "GameFramework/PlayerState.h"
#include "3C/AttackComponent.h"
#include "ProjectGameState.h"
#include "ProjectGameInstance.h"
#include "GUI/InGame_HUD.h"
#include "Utils/ProjectUtils.h"
#include "PlayerState/ProjetPlayerState.h"
#include <Net/UnrealNetwork.h>
#include <Utils/ProjectUtils.h>


AShip::AShip()
{
	PrimaryActorTick.bCanEverTick = true;
	arm = CreateDefaultSubobject<USpringArmComponent>("Arm");
	cam = CreateDefaultSubobject<UCameraComponent>("Camera");
	pseudo = CreateDefaultSubobject<UTextRenderComponent>("Pseudo");

	shootLeft = CreateDefaultSubobject<USceneComponent>("ShootLeft");
	shootRight = CreateDefaultSubobject<USceneComponent>("ShootRight");

	arm->SetupAttachment(RootComponent);
	cam->SetupAttachment(arm);
	pseudo->SetupAttachment(RootComponent);

	shootLeft->SetupAttachment(RootComponent);
	shootRight->SetupAttachment(RootComponent);

	attackComponent = CreateDefaultSubobject<UAttackComponent>("Attack Component");
	AddOwnedComponent(attackComponent);
}

void AShip::BeginPlay()
{
	Super::BeginPlay();
	APlayerController* _player = GetWorld()->GetFirstPlayerController();
	UEnhancedInputLocalPlayerSubsystem* _subsystem = ULocalPlayer::GetSubsystem< UEnhancedInputLocalPlayerSubsystem>(_player->GetLocalPlayer());
	_subsystem->ClearAllMappings();
	_subsystem->AddMappingContext(context.LoadSynchronous(), 0);
	GetWorldTimerManager().SetTimer(playerStatetimer, this, &AShip::ActualizePlayerState, 10);
	GetWorldTimerManager().SetTimer(pseudoTimer, this, &AShip::UpdatePSeudo, 1);
	onDead.AddDynamic(this, &AShip::Dead);
}

void AShip::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	UpdateSpringArmPosition();
	if (axisRotate > 0 && GetActorRotation().Roll < 8)
		AddControllerRollInput(axisRotate * speedRotateRoll);

	else if (axisRotate < 0 && GetActorRotation().Roll > -8)
		AddControllerRollInput(axisRotate * speedRotateRoll);
	else if (axisRotate == 0)
		if (GetActorRotation().Roll != 0)
			AddControllerRollInput(-rollActor * speedRotateRoll);

	if (HasAuthority())
		rollActor = GetActorRotation().Roll;
	else
		Rep_OnUpdateRoll();

}

void AShip::RotationInputLerpToZero()
{
	axisRotateTimer += DELTA * 500;
	if (axisRotateTimer > 1)
		axisRotateTimer = 1;
	AddControllerYawInput(FMath::LerpStable(DELTA * axisRotate, 0, axisRotateTimer));
}

void AShip::NoRotateMovement()
{
	noRotation = true;
}

void AShip::UpdateShipMovement()
{
	//params.shipStaticSpeedMovementZ += DELTA * params.DeltaMultiplierStaticSpeedMovement;
	//params.shipStaticSpeedMovementPitch += DELTA * params.DeltaMultiplierStaticSpeedMovement / 1.3; //magic number de fdp
	//params.shipStaticSpeedMovementRoll += DELTA * params.DeltaMultiplierStaticSpeedMovement / 2.7; //magic number de fdp
	//SetActorLocation(FVector(0, 0, params.ShipStaticMovementHeightRange * FMath::Sin(params.shipStaticSpeedMovementZ)));
	//GetMesh()->SetRelativeRotation(FRotator(params.ShipStaticMovementPitchRange * FMath::Sin(params.shipStaticSpeedMovementPitch), 0,
	//	params.ShipStaticMovementRollRange * FMath::Sin(params.shipStaticSpeedMovementRoll)));
}

void AShip::UpdateSpringArmPosition()
{
	arm->SetRelativeRotation(FMath::RInterpTo(arm->GetRelativeRotation(), FRotator(mousepositionVector.Y, mousepositionVector.X, 0), DELTA, 1000));
}

void AShip::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	UEnhancedInputComponent* _input = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	_input->BindAction(forward, ETriggerEvent::Triggered, this, &AShip::Move);
	_input->BindAction(rotate, ETriggerEvent::Triggered, this, &AShip::Rotate);
	_input->BindAction(rotate, ETriggerEvent::Completed, this, &AShip::Rotate);
	_input->BindAction(moveCamera, ETriggerEvent::Triggered, this, &AShip::MoveCamera);
	_input->BindAction(shootLeftInput, ETriggerEvent::Started, attackComponent.Get(), &UAttackComponent::ShootLeft);
	_input->BindAction(shootRightInput, ETriggerEvent::Started, attackComponent.Get(), &UAttackComponent::ShootRigth);
	_input->BindAction(startChat, ETriggerEvent::Started, this, &AShip::StartChat);
}

void AShip::ActualizePlayerState()
{
	projetGS = GetWorld()->GetGameState<AProjectGameState>();
	projetPS = GetPlayerState<AProjetPlayerState>();
	AShip* _char = GetWorld()->GetFirstPlayerController()->GetPawn<AShip>();
	if (!projetGS)
	{
		LOG_C_T("[ChatTestChar/ActualizePlayerState] -> _projetGS is null", Red, 5);
		return;
	}
	if (!projetPS)
	{
		LOG_C_T("[ChatTestChar/ActualizePlayerState] -> projetPS is null", Red, 5);
		return;
	}
	if (!_char)
	{
		LOG_C_T("[ChatTestChar/ActualizePlayerState] -> _char is null", Red, 5);
		return;
	}
	if (this == _char)
	{
		projetPS->BindToGameTestChatEvent(projetGS);
	}

}

void AShip::Move(const FInputActionValue& _value)
{
	float _axis = _value.Get<float>();

	AddMovementInput(GetActorForwardVector() * _axis * speedForward);
}

void AShip::Rotate(const FInputActionValue& _value)
{
	axisRotate = _value.Get<float>();
	//if (axisRotate > 0 && GetActorRotation().Roll < 8)
	//	AddControllerRollInput(axisRotate);
	//else if (axisRotate < 0 && GetActorRotation().Roll > -8)
	//	AddControllerRollInput(axisRotate);

	AddControllerYawInput(axisRotate * speedRotate);

}

void AShip::MoveCamera(const FInputActionValue& _value)
{
	FVector2D _vector = _value.Get<FVector2D>();
	mousepositionVector.X += _vector.X;
	float _newY = mousepositionVector.Y + _vector.Y;
	mousepositionVector.Y = ClampPitch(_newY);
}

float AShip::ClampYaw(int _angle)
{
	return _angle % 360;
}

float AShip::ClampPitch(float _angle)
{
	if (_angle < -30)
		return -30;
	if (_angle > 1)
		return 1;
	return _angle;
}

void AShip::StartChat(const FInputActionValue& _value)
{
	GET_INGAME_HUD(LOG("[AChatTestCharacter/SendMessage] -> HUD Cast failed!"), _hud);
	TObjectPtr<UChatTestWidget> _widget = _hud->GetChatTestWidget();
	if (!chatIsOpen)
		OpenChatInputBox(_widget);
	else
		SendMessage(_widget);

}

void AShip::OpenChatInputBox(TObjectPtr<UChatTestWidget> _widget)
{
	chatIsOpen = true;
	_widget->SetVisibility(ESlateVisibility::Visible);
	_widget->GetChatInputBox()->SetFocus();
}

void AShip::SendMessage(TObjectPtr<UChatTestWidget>_widget)
{
	FString _message = _widget->GetChatInputBox()->GetText().ToString();
	FString _result = GetPlayerState<AProjetPlayerState>()->GetPlayerName() + ": " + _message;
	if (_message == "")
		_widget->SetVisibility(ESlateVisibility::Hidden);
	else
	{
		if (HasAuthority())
			projetGS->MulticastRPC_SendMessage(_result);
		else
			ServerRPC_SendMessageToServer(_result);
		_widget->GetChatInputBox()->SetText(FText());
		_widget->SetVisibility(ESlateVisibility::Hidden);
	}
	UWidgetBlueprintLibrary::SetInputMode_GameOnly(GetController<APlayerController>());
	chatIsOpen = false;
}

void AShip::ServerRPC_SendMessageToServer_Implementation(const FString& _message)
{
	projetGS->MulticastRPC_SendMessage(_message);
}

void AShip::UpdatePSeudo()
{
	if (pseudo && GetPlayerState<AProjetPlayerState>())
	{
		pseudo->SetText(FText::FromString(GetPlayerState<AProjetPlayerState>()->GetPlayerName()));
		GetWorldTimerManager().ClearTimer(pseudoTimer);
	}
}

void AShip::Dammage(float _dammage)
{
	life -= _dammage;
	if (life <= 0)
	{
		onDead.Broadcast();
	}
	onUpdateLife.Broadcast();
}

void AShip::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AShip, rollActor);
}

void AShip::Dead()
{
	Destroy();
}

void AShip::Rep_OnUpdateRoll()
{
	SetActorRotation(FRotator(GetActorRotation().Pitch, GetActorRotation().Yaw, rollActor));
}
