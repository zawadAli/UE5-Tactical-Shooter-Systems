// Fill out your copyright notice in the Description page of Project Settings.


#include "MyCar.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"

// Sets default values
AMyCar::AMyCar()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	CapsuleComponent = CreateDefaultSubobject<UCapsuleComponent>(TEXT("MyCollisionCapsule"));
	RootComponent = CapsuleComponent;
	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMesh->SetupAttachment(CapsuleComponent);
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(CapsuleComponent);
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm);


}

// Called when the game starts or when spawned
void AMyCar::BeginPlay()
{
	Super::BeginPlay();
	
}



// Called every frame
void AMyCar::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AMyCar::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	PlayerInputComponent->BindAxis(TEXT("moveForward"), this, &AMyCar::Moveforward);
	PlayerInputComponent->BindAxis(TEXT("moveRight"), this, &AMyCar::Moveright);
}

void AMyCar::Moveforward(float moveValue)
{
	FVector CarL = FVector::ZeroVector;
	CarL.X = moveValue * GetWorld()->GetDeltaSeconds() * Speed;
	AddActorLocalOffset(CarL, true);
	if (moveValue == 0) {
		isCarMoving = false;
	}
	else {
		isCarMoving = true;
	}
}

void AMyCar::Moveright(float moveValue)
{
	if (isCarMoving) {
		FRotator CarR = FRotator::ZeroRotator;
		CarR.Yaw = moveValue * GetWorld()->GetDeltaSeconds() * turn;
		AddActorLocalRotation(CarR);
	}   
}
