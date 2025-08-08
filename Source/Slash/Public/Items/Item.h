// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Item.generated.h"

// Forward declarations (see Bird.h file for more information).
class USphereComponent;
class UNiagaraComponent;
class UNiagaraSystem;

enum class EItemState : uint8
{
	EIS_Hovering,
	EIS_Equipped
};

UCLASS()
class SLASH_API AItem : public AActor
{
	GENERATED_BODY()
	
public:	// Will this be called from outside the class?
	// Sets default values for this actor's properties.
	AItem();
	// Called every frame.
	virtual void Tick(float DeltaTime) override;

protected: // Will this be called from a child class?
	// Called when the game starts or when spawned.
	virtual void BeginPlay() override;
	
	/* 
	* Variable initialisation, slightly more efficient than assigning a value in the constructor body.
	*
	* The UPROPERTY macro exposes the variable to blueprint in UE editor.
	* EditDefaultsOnly exposes the variable to the details panel of the default Item blueprint only.
	* EditInstanceOnly exposes the variable to the details panel of individual instances in the world.
	* EditAnywhere exposes the variable on all details panels.

	* BlueprintReadOnly and BlueprintReadWrite exposes variables to the event graph of this class' blueprint, but cannot be used on private variables.
	*/
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sine Parameters")
	float Amplitude = 0.25f; 
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sine Parameters")
	float Frequency = 5.f;
	
	/*
	* BlueprintCallable exposes a function to the event graph of the class blueprint
	* BlueprintPure does the same thing but also removes input execution pins
	*/
	UFUNCTION(BlueprintPure)
	float TransformedSin();

	UFUNCTION(BlueprintPure)
	float TransformedCos();

	template<typename T> // Template function, where we can specify an input type of our choosing when we call the function in the .cpp file.
	T Avg(T First, T Second);

	/* 
	* Callback function bound to a Primitive Component on the ComponentBeginOverlap 'dynamic multicast' delegate.
	* Inputs taken from the OnComponentBeginOverlap delegate in the PrimitiveComponent.h file.
	* The FHitResult 'reference' (&) for SweepResult allows us to be efficient by passing in the actual value and not just a copy while adding const keeps us from changing said value.
	*/
	UFUNCTION()
	virtual void OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	virtual void OnSphereEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	virtual void SpawnPickupSystem();
	virtual void SpawnPickupSound();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UStaticMeshComponent> ItemMesh; // Use the TObjectPtr<> wrapper instead of * as recommended by the UE documentation.

	EItemState ItemState = EItemState::EIS_Hovering;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USphereComponent> SphereComponent;

	UPROPERTY(EditAnywhere)
	TObjectPtr<UNiagaraComponent> ItemEffect;

	UPROPERTY(EditAnywhere)
	TObjectPtr<UNiagaraSystem> PickupEffect;

	UPROPERTY(EditAnywhere)
	TObjectPtr<USoundBase> PickupSound;

private: // Will this class be the only class that will call this?
	// To expose a private variable to the event graph, you can use meta specifiers.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	float RunningTime = 0.f;
};

template<typename T>
inline T AItem::Avg(T First, T Second) // Takes in any input type for T, given that it supports addition and division.
{
	return (First + Second) / 2;
}
