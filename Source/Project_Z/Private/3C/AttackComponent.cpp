// Fill out your copyright notice in the Description page of Project Settings.


#include "3C/AttackComponent.h"
#include <Projectile.h>
#include "3C/Ship.h"
#include"Utils/ProjectUtils.h"
#include "NiagaraFunctionLibrary.h"

UAttackComponent::UAttackComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UAttackComponent::BeginPlay()
{
	Super::BeginPlay();
	ignoreShip = Cast<AShip>(GetOwner());
}

void UAttackComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

void UAttackComponent::ShootRigth(const FInputActionValue& _value)
{
	if (!canShoot)
		return;
	canShoot = false;
	GetOwner()->GetWorldTimerManager().SetTimer(shootTimer, this, &UAttackComponent::SetCanShoot, timeShoot, false);
	ServerRPC_ShootRigth();
}

void UAttackComponent::ShootLeft(const FInputActionValue& _value)
{
	if (!canShoot)
		return;
	canShoot = false;
	GetOwner()->GetWorldTimerManager().SetTimer(shootTimer, this, &UAttackComponent::SetCanShoot, timeShoot, false);
	ServerRPC_ShootLeft();
}

void UAttackComponent::SetCanShoot()
{
	canShoot = true;
}


void UAttackComponent::ServerRPC_ShootLeft_Implementation()
{
	AProjectile* _projectil = GetWorld()->SpawnActor<AProjectile>(projectilSpawn, ignoreShip->GetShootLeft()->GetComponentLocation(), ignoreShip->GetActorRotation() + ignoreShip->GetShootLeft()->GetRelativeRotation());
	if (!_projectil)
	{
		LOG("projectil is Null in UAttackComponent variable _projectil");
		return;
	}
	_projectil->SetIgnoreShip(ignoreShip);
	MulticastRPC_SpawnFX(ignoreShip->GetShootLeft()->GetComponentLocation(), ignoreShip->GetActorRotation() + ignoreShip->GetShootLeft()->GetRelativeRotation());
}

void UAttackComponent::ServerRPC_ShootRigth_Implementation()
{
	AProjectile* _projectil = GetWorld()->SpawnActor<AProjectile>(projectilSpawn, ignoreShip->GetShootRight()->GetComponentLocation(), ignoreShip->GetActorRotation()+ ignoreShip->GetShootRight()->GetRelativeRotation());
	if (!_projectil)
	{
		LOG("projectil is Null in UAttackComponent variable _projectil");
		return;
	}
	_projectil->SetIgnoreShip(ignoreShip);
	MulticastRPC_SpawnFX(ignoreShip->GetShootRight()->GetComponentLocation(), ignoreShip->GetActorRotation() + ignoreShip->GetShootRight()->GetRelativeRotation());
}

void UAttackComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	GetOwner()->GetWorldTimerManager().ClearTimer(shootTimer);
}

void UAttackComponent::MulticastRPC_SpawnFX_Implementation(FVector _location,FRotator _rotation)
{
	if (!niagara)
	{
		LOG("niagara is Null in UAttackComponent");
		return;
	}
	UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), niagara, _location, _rotation);
}
