// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InputMappingContext.h"
#include "NiagaraSystem.h"
#include "AttackComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class PROJECT_Z_API UAttackComponent : public UActorComponent
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere)
		TSubclassOf<class AProjectile> projectilSpawn = nullptr;
	UPROPERTY(EditAnywhere)
		TObjectPtr<UNiagaraSystem> niagara = nullptr;
	UPROPERTY(EditAnywhere)
		float timeShoot = 2;
	UPROPERTY()
	TObjectPtr<class AShip> ignoreShip = nullptr;

	FTimerHandle shootTimer;
	bool canShoot = true;
public:	
	UAttackComponent();

protected:
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	UFUNCTION(Server, Reliable, BlueprintCallable) void ServerRPC_ShootRigth();
	UFUNCTION(Server, Reliable, BlueprintCallable) void ServerRPC_ShootLeft();

	UFUNCTION(NetMulticast, Reliable, BlueprintCallable) void MulticastRPC_SpawnFX(FVector _location, FRotator _rotation);
	void SetCanShoot();
public:
	void ShootRigth(const FInputActionValue& _value);
	void ShootLeft(const FInputActionValue& _value);
};
