// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "HealthBar.generated.h"

class UProgressBar;

/**
 * 
 */
UCLASS()
class SLASH_API UHealthBar : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UPROPERTY(meta = (BindWidget)) // Links our HealthBar C++ variable to the HealthBar blueprint variable in the widget blueprint WBP_HealthBar, but the names must match!
	TObjectPtr<UProgressBar> HealthBar;
};
