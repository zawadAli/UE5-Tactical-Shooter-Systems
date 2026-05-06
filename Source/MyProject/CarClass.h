// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "NiagaraSystem.h"
#include "CarClass.generated.h"

class AExplodeCarClass;
UCLASS()
class MYPROJECT_API ACarClass : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ACarClass();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;


	void Move(float MoveValue);
	void Turn(float TurnValue);
	/*void RollControl(float roll);*/

private:
	float MaxHealth = 100.f;
	float CurrentHealth;
	bool bExplosionSpawned = false;

	UFUNCTION(BlueprintPure)
	bool IsDead() const;

	UPROPERTY(EditDefaultsOnly, Category = "VFX")
	class UNiagaraSystem* CarEmitter;

	UPROPERTY(EditDefaultsOnly, Category = "VFX")
	class UNiagaraSystem* CarDamage;

	UPROPERTY(EditAnywhere)
	class USoundBase* CarSound;

	UPROPERTY(EditAnywhere)
	TSubclassOf<AExplodeCarClass> ExplodeCarBP;

	class AExplodeCarClass* SpawnCar;
};
