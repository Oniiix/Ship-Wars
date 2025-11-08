// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Projectile.generated.h"

class AShip;

UCLASS()
class PROJECT_Z_API AProjectile : public AActor
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
		TObjectPtr<UStaticMeshComponent> mesh = nullptr;
	//UPROPERTY(EditAnywhere)
	//	int forceProjectile = 1100;
	UPROPERTY(EditAnywhere, Category = Projectile)
		float speedProjectile = 200;
	UPROPERTY(EditAnywhere, Category = Projectile)
		float lifeSpam = 0.5;
	UPROPERTY(EditAnywhere, Category = Projectile)
		float damage = 2.f;

	TObjectPtr<AShip> ignoreShip;

public:	
	AProjectile();
	FORCEINLINE void SetIgnoreShip(TObjectPtr<AShip> _ignoreShip) { ignoreShip = _ignoreShip; }
	FORCEINLINE UStaticMeshComponent* GetStaticMesh() { return mesh; }
private:
	virtual void NotifyActorBeginOverlap(AActor* OtherActor) override;
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
};
