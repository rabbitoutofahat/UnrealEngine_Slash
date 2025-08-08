// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "InputActionValue.h" // Can't forward declare FInputActionValue because it isn't a pointer here.
#include "Bird.generated.h" // .generated.h must be the final include.
/*
* You must include header files when:
* - Inheriting from a parent class;
* - When you need the type's size (i.e., constructing a new instance of the class)
* - When accessing member variables/functions.
*/

class UCapsuleComponent;
class USkeletalMeshComponent;
class UInputMappingContext;
class UInputAction;
class USpringArmComponent;
class UCameraComponent;
/*
* Forward declaration - declaring a class type without actually defining it.
* When we forward declare, UCapsuleComponent is considered an 'incomplete type' - a type that
* describes an identifier without information needed to determine its size.
*/

UCLASS()
class SLASH_API ABird : public APawn
{
	GENERATED_BODY()

public:
	ABird();
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input.
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> BirdMappingContext; // Mapping context for enhanced input systems.

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> MoveAction; // Allows us to add our input action for enhanced input systems to our Bird pawn(s).

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> LookAction;
    
	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
    /* --OLD INPUT SYSTEM-- 
	* void MoveForward(float Value);
	* void Turn(float Value);
	* void LookUp(float Value);
	*/

private:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UCapsuleComponent> Capsule;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USkeletalMeshComponent> BirdMesh;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USpringArmComponent> CameraBoom;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UCameraComponent> ViewCamera;
};
