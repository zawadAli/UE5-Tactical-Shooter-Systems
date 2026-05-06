// Fill out your copyright notice in the Description page of Project Settings.


#include "CarClass.h"
#include "Kismet/GameplayStatics.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "ExplodeCarClass.h"

// Sets default values
ACarClass::ACarClass()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ACarClass::BeginPlay()
{
	Super::BeginPlay();
	CurrentHealth = MaxHealth;
}

// Called every frame
void ACarClass::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (CurrentHealth <= 60.f && !bExplosionSpawned) {
		bExplosionSpawned = true;
		UNiagaraFunctionLibrary::SpawnSystemAttached(
			CarDamage,
			GetRootComponent(),      // Attach to the main body
			NAME_None,               // Leave this as NAME_None
			FVector(150, 0, 50),       // Use this to move it up slightly (Z-axis)
			FRotator::ZeroRotator,
			EAttachLocation::KeepRelativeOffset,
			true
		);
	}
	if (IsDead()) {
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(
			GetWorld(),
			CarEmitter,
			GetActorLocation()
		);
		UGameplayStatics::SpawnSoundAtLocation(
			GetWorld(),
			CarSound,
			GetActorLocation()
		);
		FVector SpawnLocation = GetMesh()->GetComponentLocation();
		SpawnCar = GetWorld()->SpawnActor<AExplodeCarClass>(
			ExplodeCarBP,
			SpawnLocation,
			GetActorRotation()
		);
		Destroy();
		//SetLifeSpan(2.0f);
	}
}

// Called to bind functionality to input
void ACarClass::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	PlayerInputComponent->BindAxis(TEXT("MoveForwardBackward"), this, &ACarClass::Move);
	PlayerInputComponent->BindAxis(TEXT("CarTurn"), this, &ACarClass::Turn);
	//PlayerInputComponent->BindAxis(TEXT("RollControl"), this, &ACarClass::RollControl);
}

float ACarClass::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	float AppliedDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
	AppliedDamage = FMath::Min(CurrentHealth, AppliedDamage);
	CurrentHealth -= AppliedDamage;

	//if (IsDead()) {
	//	AShooterGameModeBase* GameMode = GetWorld()->GetAuthGameMode<AShooterGameModeBase>();
	//	if (GameMode != nullptr) {
	//		GameMode->PawnKilled(this);
	//	}
	//}

	return AppliedDamage;
}

void ACarClass::Move(float MoveValue) {
	FVector CarLocation(0.f);
	CarLocation.X = MoveValue * 600.f * UGameplayStatics::GetWorldDeltaSeconds(this);
	AddActorLocalOffset(CarLocation, true);
}

void ACarClass::Turn(float TurnValue) {
	//FRotator CarRotator(0);
	float CarRotator = TurnValue * 45.0 * UGameplayStatics::GetWorldDeltaSeconds(this);
	AddControllerYawInput(CarRotator);
}

bool ACarClass::IsDead() const {
	return CurrentHealth <= 0.f;
}