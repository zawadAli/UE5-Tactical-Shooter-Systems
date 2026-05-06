// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "NiagaraSystem.h"
#include "ShooterCharacter.generated.h"


class ADoorActor;
UCLASS()
class MYPROJECT_API AShooterCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AShooterCharacter();
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	//virtual void AddMovementInput(FVector WorldDirection, float ScaleValue, bool bForce);

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	void CharacterShoot();

	UFUNCTION(BlueprintPure)
	bool IsDead() const;

	UFUNCTION(BlueprintPure)
	float GetHealthPercentage() const;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	FVector GetDoorLocation();

private:
	class AGunActor* GunSpawn;

	void MoveForward(float MoveValue);
	void MoveRight(float MoveValue);
	void Lookup(float MoveValue);
	void Lookright(float MoveValue);
	void ZoomIn();
	void ZoomOut();

	UPROPERTY(EditAnywhere)
	float MaxHealth = 100.f;
	float CurrentHealth;
	bool bHasDied = false;
	class UCameraComponent* MyBP_Camera;

	UPROPERTY(EditAnywhere)
	float CameraFieldOfView = 90.f;

	UPROPERTY(EditAnywhere)
	float CameraFieldOfViewZoomIn = 45.f;
	
	UPROPERTY(EditAnywhere)
	TSubclassOf<AGunActor> GunBPClass;

	UPROPERTY(EditDefaultsOnly, Category = "VFX")
	class UNiagaraSystem* DeathEffect;

	UPROPERTY(EditAnywhere)
	ADoorActor* DoorClassBP;
};
