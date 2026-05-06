// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "AIPeopleController.generated.h"

/**
 * 
 */
UCLASS()
class MYPROJECT_API AAIPeopleController : public AAIController
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;
private:
	UPROPERTY(EditAnywhere)
	class UBehaviorTree* AIBehaviorTree;

	UPROPERTY(EditAnywhere)
	FVector CharacterWalkDistance;
	
};
