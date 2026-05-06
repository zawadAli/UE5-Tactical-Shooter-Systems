// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "NiagaraSystem.h"
#include "GunActor.generated.h"

UCLASS()
class MYPROJECT_API AGunActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AGunActor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame  
	virtual void Tick(float DeltaTime) override;

private:
	UPROPERTY(EditAnywhere)
	class USceneComponent* RootComp;

	UPROPERTY(EditAnywhere)
	class USkeletalMeshComponent* Gun;
	UPROPERTY(EditDefaultsOnly, Category = "VFX")
	class UNiagaraSystem* ImpactEffectNiagara;
	UPROPERTY(EditDefaultsOnly, Category = "VFX")
	class UNiagaraSystem* MyNiagaraAsset;

	UPROPERTY(EditDefaultsOnly)
	float EndLocation = 1000.f;
	UPROPERTY(EditDefaultsOnly)
	float Damage = 10.f;

	UPROPERTY(EditAnywhere)
	USoundBase* MuzzleSound;
public:
	void GunShoot();
	void DestroyGun();

};
