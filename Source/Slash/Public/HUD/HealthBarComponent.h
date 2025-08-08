// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/WidgetComponent.h"
#include "HealthBarComponent.generated.h"

class UHealthBar;

/**
 * 
 */
UCLASS()
class SLASH_API UHealthBarComponent : public UWidgetComponent
{
	GENERATED_BODY()
	
public:
	void SetHealthPercent(float Percent);

private:
	// The purpose of this member variable is to avoid casting multiple times in the SetHealthPercent() function which gets called frequently, as casting is an expensive process.
	UPROPERTY() // Ensures HealthBar starts off as a null pointer.
	TObjectPtr<UHealthBar> HealthBarWidget; 
};
