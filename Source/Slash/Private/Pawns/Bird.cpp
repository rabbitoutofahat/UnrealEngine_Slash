// Fill out your copyright notice in the Description page of Project Settings.


#include "Pawns/Bird.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "Components/InputComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
/*
* Makes the forward declared UCapsuleComponent a complete type.
* Including header files in other header files can lead to code bloat, whereas forward 
* declarations ensures we're including other header files only where they are needed.
* Including header files in other header files can also lead to circular dependencies, leading to compiler errors.
*/ 

ABird::ABird()
{
	PrimaryActorTick.bCanEverTick = true;

	Capsule = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Capsule"));
	Capsule->SetCapsuleHalfHeight(20.f);
	Capsule->SetCapsuleRadius(15.f);
	SetRootComponent(Capsule);

	BirdMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("BirdMesh"));
	BirdMesh->SetupAttachment(GetRootComponent()); // Function that lets us attach our skeletal mesh to the root component (to a socket too if available).

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom")); // More useful to attach a camera to a spring arm then try to position the camera on its own.
	CameraBoom->SetupAttachment(GetRootComponent());
	CameraBoom->TargetArmLength = 300.f;

	ViewCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("ViewCamera"));
	ViewCamera->SetupAttachment(CameraBoom);

	AutoPossessPlayer = EAutoReceiveInput::Player0; 
}

void ABird::BeginPlay()
{
	Super::BeginPlay();
	
	// First step of enhanced input - getting the Controller and casting to PlayerController, then keeping it as a variable in local scope of an if statement.
	if (APlayerController* PlayerController = Cast<APlayerController>(GetController())) 
	{
	    // Second step - initialise Subsystem by getting the ULocalPlayer and calling GetSubsystem, specifying UEnhancedInputLocalPlayerSubsystem as its template and passing in the LocalPlayer.
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			// Third step - pass in BirdMappingContext for the mapping context with priority 0.
			Subsystem->AddMappingContext(BirdMappingContext, 0);
		}
	}
}

void ABird::Move(const FInputActionValue& Value)
{
	const float DirectionValue = Value.Get<float>(); // For 1D movement, either 1.0 (moving forward) or -1.0 (moving backward).

	if (Controller && (DirectionValue != 0.f))
	{
		FVector Forward = GetActorForwardVector(); // Get the forward direction.
		AddMovementInput(Forward, DirectionValue); // Move a distance equal to the Direction Value in the direction of the Forward Vector 
	}
}

/* --OLD INPUT SYSTEM--
void ABird::MoveForward(float Value) // Callback function, needs to bind to the MoveForward() axis mapping.
{
	if (Controller  && (Value != 0.f))
	{
		FVector Forward = GetActorForwardVector();
		AddMovementInput(Forward, Value);
	}
}
*/

void ABird::Look(const FInputActionValue& Value)
{
	const FVector2D LookAxisValue = Value.Get<FVector2D>(); // Get the change in X and Y directions from IA_Look's mapping context mouse-movement inputs.
	if (GetController())
	{
		AddControllerYawInput(LookAxisValue.X);
		AddControllerPitchInput(LookAxisValue.Y);
	}
}

void ABird::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void ABird::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent))
	{
		// BindAction() is a function that binds our Move callback to our Move function.
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ABird::Move); // Binds IA_Move (once selected as our MoveAction) to our Move function.
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ABird::Look);
	}

	/* --OLD INPUT SYSTEM--
	* PlayerInputComponent->BindAxis(FName("MoveForward"), this, &ABird::MoveForward);
	* PlayerInputComponent->BindAxis(FName("Turn"), this, &ABird::Turn);
	* PlayerInputComponent->BindAxis(FName("LookUp"), this, &ABird::LookUp);
	* 
	* Binds our MoveForward() function to the "MoveForward" axis mapping, thus MoveForward()
	* will now be called every single frame, returning a value equal to our 'scale' (1.0 by default) 
	* if the key the function is bound to (usually W) is pressed, and returning a value of 0.0 if
	* the key is not pressed.
	*/ 
}

