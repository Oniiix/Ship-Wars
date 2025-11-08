// Fill out your copyright notice in the Description page of Project Settings.


#include "Projectile.h"
#include <Net/UnrealNetwork.h>
#include "Kismet/KismetSystemLibrary.h"
#include "3C/Ship.h"
#include"Utils/ProjectUtils.h"

AProjectile::AProjectile()
{
	PrimaryActorTick.bCanEverTick = true;
	mesh = CreateDefaultSubobject<UStaticMeshComponent>("Mesh");
	RootComponent = mesh;
	bReplicates = true;
}

void AProjectile::BeginPlay()
{
	Super::BeginPlay();
	SetLifeSpan(lifeSpam);
}

void AProjectile::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	SetActorLocation(GetActorLocation() + GetActorForwardVector() * GetWorld()->DeltaTimeSeconds * speedProjectile);
}

void AProjectile::NotifyActorBeginOverlap(AActor* OtherActor)
{
	if (ignoreShip == OtherActor || !ignoreShip)
		return;
	AShip* _ship = Cast<AShip>(OtherActor);
	if (!_ship)
		return;
	_ship->Dammage(damage);
	_ship->OnUpdateLife().Broadcast();
	Destroy();
}



