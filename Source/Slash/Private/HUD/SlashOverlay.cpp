// Fill out your copyright notice in the Description page of Project Settings.


#include "HUD/SlashOverlay.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"

void USlashOverlay::SetHealthBarPercent(float Percent)
{
	if (HealthBar)
	{
		HealthBar->SetPercent(Percent);
	}
}

void USlashOverlay::SetStaminaBarPercent(float Percent)
{
	if (StaminaBar)
	{
		StaminaBar->SetPercent(Percent);
	}
}

void USlashOverlay::SetGold(int32 Gold)
{
	if (GoldCount)
	{
		const FString GoldString = FString::Printf(TEXT("%d"), Gold); 
		const FText GoldText = FText::FromString(GoldString); // FromString takes an FString and returns an FText with the same text value.
		GoldCount->SetText(GoldText);
	}
}

void USlashOverlay::SetSouls(int32 Souls)
{
	if (SoulCount)
	{
		const FString SoulString = FString::Printf(TEXT("%d"), Souls);
		const FText SoulText = FText::FromString(SoulString); // FromString takes an FString and returns an FText with the same text value.
		SoulCount->SetText(SoulText);
	}
}
