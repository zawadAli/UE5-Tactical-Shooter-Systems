// Fill out your copyright notice in the Description page of Project Settings.


#include "AIPeopleCharacter.h"
#include "ShooterGameModeBase.h"
#include "Components/CapsuleComponent.h" 
#include "GameFramework/CharacterMovementComponent.h"

// Sets default values
AAIPeopleCharacter::AAIPeopleCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AAIPeopleCharacter::BeginPlay()
{
	Super::BeginPlay();
	CurrentHealth = MaxHealth;
}

// Called every frame
void AAIPeopleCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (IsDead()) {
		DetachFromControllerPendingDestroy();
		GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}

}

// Called to bind functionality to input
void AAIPeopleCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}
bool AAIPeopleCharacter::IsDead() const
{
	return CurrentHealth <= 0;
}

float AAIPeopleCharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	float AppliedDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
	AppliedDamage = FMath::Min(CurrentHealth, AppliedDamage);
	CurrentHealth -= AppliedDamage;
	UCharacterMovementComponent*  Movement = GetCharacterMovement();
	Movement->MaxWalkSpeed = 300.f;
	if (IsDead()) {
		AShooterGameModeBase* GameMode = GetWorld()->GetAuthGameMode<AShooterGameModeBase>();
		if (GameMode != nullptr) {
			GameMode->PawnKilled(this);
		}
	}

	return AppliedDamage;
}

