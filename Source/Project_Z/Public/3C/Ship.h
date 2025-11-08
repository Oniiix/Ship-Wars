// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/TextRenderComponent.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "../PlayerState/ProjetPlayerState.h"
#include "InputMappingContext.h"
#include "../Projectile.h"
#include "Ship.generated.h"

class UAttackComponent;
USTRUCT()
struct FShipMovementParams
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, meta = (UIMin = 200, UIMax = 1000, ClampMin = 200, ClampMax = 1000))
	float DeltaMultiplierStaticSpeedMovement = 200;
	UPROPERTY()
	float shipStaticSpeedMovementPitch = 0;
	UPROPERTY()
	float shipStaticSpeedMovementRoll = 0;
	UPROPERTY()
	float shipStaticSpeedMovementZ = 0;
	UPROPERTY(EditAnywhere, meta = (UIMin = 30, UIMax = 200, ClampMin = 30, ClampMax = 200))
	float ShipStaticMovementHeightRange = 30;
	UPROPERTY(EditAnywhere, meta = (UIMin = 1, UIMax = 5, ClampMin = 1, ClampMax = 5))
	float ShipStaticMovementPitchRange = 30;
	UPROPERTY(EditAnywhere, meta = (UIMin = 5, UIMax = 50, ClampMin = 5, ClampMax = 50))
	float ShipStaticMovementRollRange = 30;
};

UCLASS()
class PROJECT_Z_API AShip : public ACharacter
{
	GENERATED_BODY()
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDead);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnUpdateLife);

	FOnDead onDead;
	FOnUpdateLife onUpdateLife;

	UPROPERTY(EditAnywhere)
	TObjectPtr<USpringArmComponent> arm = nullptr;
	UPROPERTY(EditAnywhere)
	TObjectPtr<UCameraComponent> cam = nullptr;
	UPROPERTY(EditAnywhere)
	TObjectPtr<UTextRenderComponent> pseudo = nullptr;
	UPROPERTY(EditAnywhere)
	TObjectPtr<UAttackComponent> attackComponent = nullptr;
	UPROPERTY(EditAnywhere)
	TObjectPtr<USceneComponent> shootLeft = nullptr;
	UPROPERTY(EditAnywhere)
	TObjectPtr<USceneComponent> shootRight = nullptr;

	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UInputMappingContext> context = nullptr;
	UPROPERTY(EditAnywhere)
	TObjectPtr<UInputAction> forward = nullptr;
	UPROPERTY(EditAnywhere)
	TObjectPtr<UInputAction> moveCamera = nullptr;
	UPROPERTY(EditAnywhere)
	TObjectPtr<UInputAction> rotate = nullptr;
	UPROPERTY(EditAnywhere)
	TObjectPtr<UInputAction> shootLeftInput = nullptr;
	UPROPERTY(EditAnywhere)
	TObjectPtr<UInputAction> shootRightInput = nullptr;
	UPROPERTY(EditAnywhere)
	TObjectPtr<UInputAction> startChat = nullptr;

	UPROPERTY(Editanywhere)
	FShipMovementParams params;
	UPROPERTY()
	TObjectPtr<AProjetPlayerState> projetPS = nullptr;
	UPROPERTY()
	TObjectPtr<AProjectGameState> projetGS = nullptr;
	UPROPERTY(EditAnywhere)
	float speedForward = 1000;
	UPROPERTY(EditAnywhere)
	float speedRotate = 0.03;
	UPROPERTY(EditAnywhere)
	float maxValue = 10;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	float life = 10;

	float axisRotate = 0;
	UPROPERTY(meta = (ClampMax = 1))
	float axisRotateTimer = 0;
	bool noRotation = false;
	UPROPERTY(EditAnywhere, ReplicatedUsing = Rep_OnUpdateRoll)
	float rollActor = 0;
	UPROPERTY(EditAnywhere)
	float speedRotateRoll = 0.05;

	UPROPERTY()
	FVector2D mousepositionVector;

	FRotator newRota;
	FTimerHandle playerStatetimer;
	FTimerHandle pseudoTimer;
	bool chatIsOpen = false;

public:
	AShip();
	FORCEINLINE FOnDead& OnDead() { return onDead; }
	FORCEINLINE FOnUpdateLife& OnUpdateLife() { return onUpdateLife; }

	FORCEINLINE TObjectPtr<USceneComponent> GetShootLeft() { return shootLeft; }
	FORCEINLINE TObjectPtr<USceneComponent> GetShootRight() { return shootRight; }
	FORCEINLINE float GetLife()const { return life; }
	FORCEINLINE TArray<FString> GetPlayerChat()const { return projetPS->GetChat(); }

	FORCEINLINE AProjetPlayerState* GetProjetPS()const { return projetPS; }

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	void Move(const FInputActionValue& _value);
	void Rotate(const FInputActionValue& _value);
	void MoveCamera(const FInputActionValue& _value);
	float ClampYaw(int _angle);
	float ClampPitch(float _angle);
	void StartChat(const FInputActionValue& _value);

public:
	void UpdatePSeudo();
	void Dammage(float _dammage);
	void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps)const;
	UFUNCTION() void Dead();
	UFUNCTION() void Rep_OnUpdateRoll();
	void SendMessage(TObjectPtr<class UChatTestWidget>_widget);
private:
	UFUNCTION(Server, Unreliable)void ServerRPC_SendMessageToServer(const FString& _message);
	void ActualizePlayerState();
	void UpdateShipMovement();
	void UpdateSpringArmPosition();
	void RotationInputLerpToZero();
	void NoRotateMovement();
	void OpenChatInputBox(TObjectPtr<UChatTestWidget> _widget);

};
