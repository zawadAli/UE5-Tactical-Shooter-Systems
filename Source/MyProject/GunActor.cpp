// Fill out your copyright notice in the Description page of Project Settings.


#include "GunActor.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/SceneComponent.h"
#include "Kismet/GameplayStatics.h"
#include "NiagaraFunctionLibrary.h"
#include "DrawDebugHelpers.h"
#include "Engine/DamageEvents.h"


// Sets default values
AGunActor::AGunActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	RootComp = CreateDefaultSubobject<USceneComponent>(TEXT("RootComp"));
	SetRootComponent(RootComp);

	Gun = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Gun"));
	Gun->SetupAttachment(RootComp);
}

// Called when the game starts or when spawned
void AGunActor::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AGunActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AGunActor::GunShoot()
{
	if (Gun == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("GunShoot failed: Gun component is null"));
		return;
	}

	if (Gun->GetSkeletalMeshAsset() == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("GunShoot failed: Gun has no skeletal mesh"));
		return;
	}

	if (MyNiagaraAsset == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("GunShoot failed: MyNiagaraAsset is null"));
		return;
	}
	UNiagaraFunctionLibrary::SpawnSystemAttached(
		MyNiagaraAsset,
		Gun,
		FName("Muzzle"),
		FVector::ZeroVector,
		FRotator::ZeroRotator,
		EAttachLocation::SnapToTargetIncludingScale,
		true
	);
	UGameplayStatics::SpawnSoundAttached(MuzzleSound, Gun, TEXT("Muzzle"));
	APawn* OwnerPawn = Cast<APawn>(GetOwner());
	if (OwnerPawn == nullptr) { return; }
	AController* OwnerController = OwnerPawn->GetController();
	if (OwnerController == nullptr) { return; }

	FVector Location;
	FRotator Rotation;
	OwnerController->GetPlayerViewPoint(Location, Rotation);

	FVector End = Location + Rotation.Vector() * EndLocation;

	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);        // ignore gun actor
	Params.AddIgnoredActor(GetOwner());  // ignore player character

	FHitResult HitLocation;
	//DrawDebugLine(GetWorld(), Location, End, FColor::Red, false, 2.f, 0, 1.f);
	bool bHit = GetWorld()->LineTraceSingleByChannel(
		HitLocation,
		Location,
		End,
		ECC_GameTraceChannel1,
		Params
	);
	
	if (bHit)
	{
		//DrawDebugPoint(GetWorld(), HitLocation.ImpactPoint, 20.f, FColor::Green, true, 2.f);
		FVector ShotDirection = -Rotation.Vector();
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(
			GetWorld(),
			ImpactEffectNiagara,
			HitLocation.ImpactPoint,
			ShotDirection.Rotation()
		);
		FPointDamageEvent DamageEvent(Damage, HitLocation, ShotDirection, nullptr);

		AActor* HitActor = HitLocation.GetActor();
		if (HitActor != nullptr) {
			HitActor->TakeDamage(Damage, DamageEvent, OwnerController, this);
		}
	}
}

void AGunActor::DestroyGun()
{
	Destroy();
}

