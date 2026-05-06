// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "ShooterPlayerController.generated.h"

/**
 * 
 */
UCLASS()
class MYPROJECT_API AShooterPlayerController : public APlayerController
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;
	//virtual void BeginPlayingState() override;
public:
	virtual void  GameHasEnded(class AActor* EndGameFocus = nullptr, bool BIsWinner = false) override;

private:
	UPROPERTY(EditAnywhere)
	TSubclassOf<class UUserWidget> LoserScreenBP;

	UPROPERTY(EditAnywhere)
	TSubclassOf<class UUserWidget> WinnerScreenBP;
	
	UPROPERTY(EditAnywhere)
	TSubclassOf<class UUserWidget> HUDBP;

	class UUserWidget* HUDScreen;
};
