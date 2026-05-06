// Fill out your copyright notice in the Description page of Project Settings.


#include "MyBTTask_Shoot.h"
#include "ShooterCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "AIController.h"

UMyBTTask_Shoot::UMyBTTask_Shoot()
{
	NodeName = TEXT("Shoot");
}

EBTNodeResult::Type UMyBTTask_Shoot::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	Super::ExecuteTask(OwnerComp, NodeMemory);
	if (OwnerComp.GetAIOwner() == nullptr) {
		return EBTNodeResult::Failed;
	}
	AShooterCharacter* Character = Cast<AShooterCharacter>(OwnerComp.GetAIOwner()->GetPawn());
	if (Character == nullptr) {
		return EBTNodeResult::Failed;
	}
	AShooterCharacter* PlayerCharacter = Cast<AShooterCharacter>(
		UGameplayStatics::GetPlayerPawn(GetWorld(), 0)
	);

	if (PlayerCharacter == nullptr)
	{
		return EBTNodeResult::Failed;
	}

	if (PlayerCharacter->IsDead())
	{
		return EBTNodeResult::Failed;
	}
	Character->CharacterShoot();
	return EBTNodeResult::Succeeded;
}
