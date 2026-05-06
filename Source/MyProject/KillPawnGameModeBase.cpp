// Fill out your copyright notice in the Description page of Project Settings.


#include "KillPawnGameModeBase.h"
#include "AIPeopleController.h"

void AKillPawnGameModeBase::PawnKilled(APawn* PawnKilled)
{
	Super::PawnKilled(PawnKilled);
	
	// 1. Get the controller and try to cast it to your AI Controller class
	AAIPeopleController* AIController = Cast<AAIPeopleController>(PawnKilled->GetController());

	if (AIController)
	{
		// Logic for when a character controlled by your AI dies
		KillCount += 1;
		UE_LOG(LogTemp, Warning, TEXT("An AI-controlled person has died!  %f"), KillCount);
		if (KillCount >= 5)
		{
			EndGame(true); // Call a function to show the Win Widget
		}
		return;
	}

	APlayerController* PlayerController = Cast<APlayerController>(PawnKilled->GetController());
	if (PlayerController != nullptr) {
		PlayerController->GameHasEnded(nullptr, false);
		return;
	}
	UE_LOG(LogTemp, Warning, TEXT("Police is Killed"));
}

void AKillPawnGameModeBase::EndGame(bool bIsWin)
{
	// Get the Player Controller
	APlayerController* PC = Cast<APlayerController>(GetWorld()->GetFirstPlayerController());

	if (PC)
	{
		// Tell the PC to show the Win or Lose screen
		// You can use a BlueprintImplementableEvent to trigger the actual Widget
		PC->GameHasEnded(nullptr, bIsWin);
	}
}

float AKillPawnGameModeBase::GetKillsRemaining() const
{
	return 5 - KillCount ;
}
