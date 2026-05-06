// Fill out your copyright notice in the Description page of Project Settings.


#include "AIShooterController.h"
#include "Kismet/GameplayStatics.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "ShooterCharacter.h"

void AAIShooterController::BeginPlay()
{
	Super::BeginPlay();
	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
	if (AIBehaviorTree != nullptr) {
		RunBehaviorTree(AIBehaviorTree);
	}
	GetBlackboardComponent()->SetValueAsVector(TEXT("PoliceLocation"), GetPawn()->GetActorLocation());
	FVector PlayerWalkDistance = GetPawn()->GetActorLocation();
	PlayerWalkDistance.X += 1000.f;
	GetBlackboardComponent()->SetValueAsVector(TEXT("PoliceWalkingDistance"), PlayerWalkDistance);

	AShooterCharacter* shooterCharacter = Cast< AShooterCharacter>(GetPawn());
	if (shooterCharacter) {
		if (shooterCharacter->GetDoorLocation() != FVector::ZeroVector) {
			GetBlackboardComponent()->SetValueAsVector(TEXT("Door"), shooterCharacter->GetDoorLocation());
		}
	}
}

void AAIShooterController::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);

	bool isLineOfSight = LineOfSightTo(PlayerPawn);
	if (isLineOfSight) {
		GetBlackboardComponent()->SetValueAsVector(TEXT("PlayerLocation"), PlayerPawn->GetActorLocation());
		
	}
	else {
		GetBlackboardComponent()->ClearValue(TEXT("PlayerLocation"));
	}
}
