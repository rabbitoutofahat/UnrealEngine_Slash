// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "HitInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UHitInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class SLASH_API IHitInterface
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	/*
	* We can override our GetHit() function for different classes to specify what actions/animations/etc should take place based on the actor of whatever class that is being hit.
	* As a result we can cast straight to our hit interface rather than the specific class being hit.
	* Adding '= 0' makes this a 'pure virtual function' A pure virtual function is a function that cannot be implemented into the class it was declared in.
	* 
	* Later in the course this gets converted into a "Blueprint Native Event", allowing for both C++ and UE Blueprint functionality.
	* While it is no longer marked as a virtual function, it is still overridable.
	* 
	* Good practice to use a const reference if we don't plan on changing the variable we pass in and don't want to make a copy.
	* 
	* Even later in the course we improve the directional hit react by having the direction of the attack come from the position of the 'hitter' 
	* relative to the actor being hit, rather than the impact point.
	*/
	UFUNCTION(BlueprintNativeEvent)
	void GetHit(const FVector& ImpactPoint, AActor* Hitter);
};
