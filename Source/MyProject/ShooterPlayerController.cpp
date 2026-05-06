// Fill out your copyright notice in the Description page of Project Settings.


#include "ShooterPlayerController.h"
#include "Blueprint/UserWidget.h"
#include "GameFramework/Actor.h"

void AShooterPlayerController::BeginPlay()
{
	HUDScreen = CreateWidget(this, HUDBP);
	if (HUDScreen != nullptr) {
		HUDScreen->AddToViewport();
	}
}

//#include "ShooterPlayerController.h"
//#include "Blueprint/UserWidget.h"
//#include "GameFramework/Actor.h"
//
//void AShooterPlayerController::BeginPlay()
//{
//	Super::BeginPlay();
//}
//
//void AShooterPlayerController::BeginPlayingState()
//{
//	Super::BeginPlayingState();

	//if (!IsLocalController())
	//{
	//	return;
	//}

	//if (HUDScreen == nullptr && HUDBP != nullptr)
	//{
	//	HUDScreen = CreateWidget<UUserWidget>(this, HUDBP);
	//	if (HUDScreen != nullptr)
	//	{
	//		HUDScreen->AddToViewport();
	//	}
	//}
//}
void AShooterPlayerController::GameHasEnded(AActor* EndGameFocus, bool BIsWinner)
{
	Super::GameHasEnded(EndGameFocus, BIsWinner);

	APawn* MyPawn = GetPawn();
	if (MyPawn) {
		// This stops the player from moving or shooting
		MyPawn->DetachFromControllerPendingDestroy();
		// OR simply:
		//MyPawn->DisableInput(this);
	}

	// 2. DISABLE CAMERA TICK (Stops the zoom/rotation)
	SetIgnoreLookInput(true);
	SetIgnoreMoveInput(true);

	if (HUDScreen != nullptr) {
		HUDScreen->RemoveFromViewport();
	}

	// 2. Decide which screen to show
	TSubclassOf<UUserWidget> ScreenToSpawn = BIsWinner ? WinnerScreenBP : LoserScreenBP;

	if (ScreenToSpawn)
	{
		UUserWidget* EndScreen = CreateWidget<UUserWidget>(this, ScreenToSpawn);
		if (EndScreen) {
			EndScreen->AddToViewport();
		}
	}

	// 3. Enable Mouse so player can click "Restart"
	bShowMouseCursor = true;
	FInputModeUIOnly InputMode;
	SetInputMode(InputMode);
}
