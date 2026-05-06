// Fill out your copyright notice in the Description page of Project Settings.


#include "ShooterCharacter.h"
#include "GunActor.h"
#include "Kismet/GameplayStatics.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "ShooterGameModeBase.h"
#include "Camera/CameraComponent.h"
#include "Components/WidgetComponent.h" 
#include "Components/CapsuleComponent.h"
#include "DoorActor.h"

// Sets default values
AShooterCharacter::AShooterCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}



// Called when the game starts or when spawned
void AShooterCharacter::BeginPlay()
{
	Super::BeginPlay();

	MyBP_Camera = FindComponentByClass<UCameraComponent>();
	GunSpawn = GetWorld()->SpawnActor<AGunActor>(GunBPClass);

	GunSpawn->AttachToComponent(GetMesh(), FAttachmentTransformRules::KeepRelativeTransform, TEXT("gun_socket_r"));

	GunSpawn->SetOwner(this);

	CurrentHealth = MaxHealth;
	
}

// Called every frame
void AShooterCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (CurrentHealth <= 0 && !bHasDied) // Check if we already died
	{
		bHasDied = true; // Set this to true immediately!
		PrimaryActorTick.SetTickFunctionEnable(false);

		if (UWidgetComponent* HealthWidget = FindComponentByClass<UWidgetComponent>())
		{
			HealthWidget->DestroyComponent(); // Completely removes the UI
		}
		GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

		USkeletalMeshComponent* CharacterMesh = GetMesh();
		if (CharacterMesh && DeathEffect) {
			UNiagaraComponent* NiagaraComp = UNiagaraFunctionLibrary::SpawnSystemAttached(
				DeathEffect,
				CharacterMesh,
				NAME_None,
				FVector::ZeroVector,
				FRotator::ZeroRotator,
				EAttachLocation::SnapToTarget,
				true
			);
		if (NiagaraComp)
		{
			// This links your character's 3D mesh to the Niagara parameter
			NiagaraComp->SetVariableObject(TEXT("User_MyMesh"), CharacterMesh);
		}
		}

		CharacterMesh->SetHiddenInGame(true);
		GunSpawn->DestroyGun();
		SetLifeSpan(5.0f);
	}
}

// Called to bind functionality to input
void AShooterCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	PlayerInputComponent->BindAxis(TEXT("moveForward"), this, &AShooterCharacter::MoveForward);
	PlayerInputComponent->BindAxis(TEXT("moveRight"), this, &AShooterCharacter::MoveRight);
	PlayerInputComponent->BindAxis(TEXT("lookup"), this, &AShooterCharacter::Lookup);
	PlayerInputComponent->BindAxis(TEXT("lookright"), this, &AShooterCharacter::Lookright);

	PlayerInputComponent->BindAction(TEXT("jump"), EInputEvent::IE_Pressed,this ,  &ACharacter::Jump);
	PlayerInputComponent->BindAction(TEXT("Shoot"), EInputEvent::IE_Pressed, this, &AShooterCharacter::CharacterShoot);
	PlayerInputComponent->BindAction(TEXT("ZoomCamera"), EInputEvent::IE_Pressed, this, &AShooterCharacter::ZoomIn);
	PlayerInputComponent->BindAction(TEXT("ZoomCamera"), EInputEvent::IE_Released, this, &AShooterCharacter::ZoomOut);

}

FVector AShooterCharacter::GetDoorLocation()
{
	if (DoorClassBP) {
		return DoorClassBP->GetActorLocation();
	}
	return FVector::ZeroVector;
}

float AShooterCharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	float AppliedDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
	AppliedDamage = FMath::Min(CurrentHealth, AppliedDamage);
	CurrentHealth -= AppliedDamage;
	if (IsDead()) {
		AShooterGameModeBase* GameMode = GetWorld()->GetAuthGameMode<AShooterGameModeBase>();
		if (GameMode != nullptr) {
			GameMode->PawnKilled(this);
		}  
	}
	
	return AppliedDamage;
}

void AShooterCharacter::MoveForward(float MoveValue) {
	AddMovementInput(GetActorForwardVector(), MoveValue, IsMoveInputIgnored());
}

void AShooterCharacter::MoveRight(float MoveValue) {
	AddMovementInput(GetActorRightVector(), MoveValue, IsMoveInputIgnored());
}

void AShooterCharacter::Lookup(float MoveValue)
{
	AddControllerPitchInput(MoveValue);
}

void AShooterCharacter::Lookright(float MoveValue)
{
	AddControllerYawInput(MoveValue);
}

bool AShooterCharacter::IsDead() const
{
	return CurrentHealth <= 0;
}

float AShooterCharacter::GetHealthPercentage() const
{
	return CurrentHealth/MaxHealth;
}

void AShooterCharacter::CharacterShoot()
{
	GunSpawn->GunShoot();
}
void AShooterCharacter::ZoomIn()
{
	if (MyBP_Camera)
	{
		MyBP_Camera->FieldOfView = CameraFieldOfViewZoomIn;
	}
}
void AShooterCharacter::ZoomOut()
{
	if (MyBP_Camera)
	{
		MyBP_Camera->FieldOfView = CameraFieldOfView;
	}
	
}


