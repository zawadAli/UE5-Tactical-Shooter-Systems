// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ShooterGameModeBase.h"
#include "KillPawnGameModeBase.generated.h"

/**
 * 
 */
UCLASS()
class MYPROJECT_API AKillPawnGameModeBase : public AShooterGameModeBase
{
	GENERATED_BODY()

public:
	virtual void PawnKilled(APawn* PawnKilled) override;
	void EndGame(bool bIsWin);
	float KillCount = 0;
	UFUNCTION(BlueprintCallable, Category = "Game Rules")
	float GetKillsRemaining() const;

};
