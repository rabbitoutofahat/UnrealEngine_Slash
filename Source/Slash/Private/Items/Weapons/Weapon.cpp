// Fill out your copyright notice in the Description page of Project Settings.


#include "Items/Weapons/Weapon.h"
#include "Characters/SlashCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "Components/SphereComponent.h"
#include "Components/BoxComponent.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Interfaces/HitInterface.h"
#include "NiagaraComponent.h"

AWeapon::AWeapon()
{
	WeaponBox = CreateDefaultSubobject<UBoxComponent>(TEXT("Weapon Box"));
	WeaponBox->SetupAttachment(GetRootComponent());
	WeaponBox->SetCollisionEnabled(ECollisionEnabled::NoCollision); // Same as Collision Presets -> Collision Enabled setting on UE editor.
	// Setting all collision channels to overlap, then changing specifically the pawn channel to ignore for our desired custom collision profile.
	WeaponBox->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Overlap);
	WeaponBox->SetCollisionResponseToChannel(ECollisionChannel::ECC_Pawn, ECollisionResponse::ECR_Ignore);

	BoxTraceStart = CreateDefaultSubobject<USceneComponent>(TEXT("Box Trace Start"));
	BoxTraceStart->SetupAttachment(GetRootComponent());
	BoxTraceEnd = CreateDefaultSubobject<USceneComponent>(TEXT("Box Trace End"));
	BoxTraceEnd->SetupAttachment(GetRootComponent());
}

void AWeapon::BeginPlay()
{
	Super::BeginPlay();

	WeaponBox->OnComponentBeginOverlap.AddDynamic(this, &AWeapon::OnBoxOverlap); // Used to bind callback to delegate.
}

void AWeapon::Equip(USceneComponent* InParent, FName InSocketName, AActor* NewOwner, APawn* NewInstigator)
{
	ItemState = EItemState::EIS_Equipped;
	SetOwner(NewOwner); // Any actor that calls GetOwner() will return the designated owner for that actor.
	SetInstigator(NewInstigator);
	AttachMeshToSocket(InParent, InSocketName);
	DisableSphereCollision();
	PlayEquipSound();
	DeactivateEmbers();
}

void AWeapon::DeactivateEmbers()
{
	if (ItemEffect)
	{
		ItemEffect->Deactivate(); // When we equip a weapon we should no longer be able to see the embers niagara effect.
	}
}

void AWeapon::DisableSphereCollision()
{
	if (SphereComponent)
	{
		// Prevents component overlap events from occurring once the weapon is equipped, which would lead to the character attempting to equip the weapon again.
		SphereComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
}

void AWeapon::PlayEquipSound()
{
	if (EquipSound)
	{
		/*
		* Static functions don't require an instance of the GameplayStatics class to exist in the world.
		* Because of this, the static function needs to know the world we're in by using a WorldContextObject,
		* which can be any object that exists within our world, such as this weapon object.
		*/
		UGameplayStatics::PlaySoundAtLocation(this, EquipSound, GetActorLocation(), 0.6f);
	}
}

void AWeapon::AttachMeshToSocket(USceneComponent* InParent, const FName& InSocketName)
{
	// Initialises a new struct specifying the transform rules seen in UE's blueprint editor.
	FAttachmentTransformRules TransformRules(EAttachmentRule::SnapToTarget, true);
	// Attaches the weapon to the scene component at the specified socket (e.g., attachs the weapon to SlashCharacter's right-hand socket.
	ItemMesh->AttachToComponent(InParent, TransformRules, InSocketName);
}

void AWeapon::OnBoxOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (ActorIsSameType(OtherActor)) return; 
	FHitResult BoxHit;
	BoxTrace(BoxHit);
	if (BoxHit.GetActor())
	{
		if (ActorIsSameType(BoxHit.GetActor())) return;
		// ApplyDamage() calls TakeDamage() which we've overriden in Enemy.h. TakeDamage() calls ReceiveDamage() which we've defined in our custom Attribute Component.
		UGameplayStatics::ApplyDamage(BoxHit.GetActor(), Damage, GetInstigator()->GetController(), this, UDamageType::StaticClass());
        ExecuteGetHit(BoxHit);
		CreateFields(BoxHit.ImpactPoint); // Called here in C++, but defined in the UE editor.
	}
}

bool AWeapon::ActorIsSameType(AActor* OtherActor)
{
	return GetOwner()->ActorHasTag(TEXT("Enemy")) && OtherActor->ActorHasTag(TEXT("Enemy")); // Prevent friendly fire.
}

void AWeapon::ExecuteGetHit(FHitResult& BoxHit)
{
	// Checks to see if the weapon (in particular the box component) has hit an actor that inherits from and implements our hit interface.
	IHitInterface* HitInterface = Cast<IHitInterface>(BoxHit.GetActor());
	if (HitInterface)
	{
		// When we call blueprint native events in C++, we 'execute' them instead.
		HitInterface->Execute_GetHit(BoxHit.GetActor(), BoxHit.ImpactPoint, GetOwner()); // Pass in the actor getting hit, the point of impact, and the owner of the weapon doing the 'hitting'.
	}
}

/*
* Get a start and end trace location.
* Create a local array ActorsToIgnore.
* Fill in the array with IgnoreActors.
* Perform a box trace.
* Add the Hit Actor to IgnoreActors, so that as the weapon continues to swing, we don't get multiple trace hits on a single actor per swing.
*/
void AWeapon::BoxTrace(FHitResult& BoxHit)
{
	const FVector Start = BoxTraceStart->GetComponentLocation();
	const FVector End = BoxTraceEnd->GetComponentLocation();
	// TArrays are template classes of arrays (arrays containing regular C++ arrays of a specified type) that can dynamically expand in size as it needs to.
	TArray<AActor*> ActorsToIgnore;
	ActorsToIgnore.Add(this);
	ActorsToIgnore.Add(GetOwner());

	for (AActor* Actor : IgnoreActors)
	{
		ActorsToIgnore.AddUnique(Actor); // If there are multiple box overlap events with the same enemy in a single attack, this ensures they only get hit once.
	}

	/*
	* Inputs for BoxTraceSingle:
	* As a static function it needs a WorldContextObject, such as *this* weapon object which exists in the world where we want to execute this function.
	* Pass in our start and end trace points.
	* Specify the size of the boxes used for the box trace.
	* Specify the rotation of the boxes used for the box trace, can pass in the rotation of the start or end point.
	* Choose a trace channel, up to 32, not too important in this context.
	* Choose whether to trace against the simple or complex collision hull of the mesh, the latter being more expensive.
	* Pass in the TArray of actors to ignore.
	* Choose if and how long to display debug trace shapes when the box trace generates a hit result.
	* Generate our hit result, BoxHit of class FHitResult, as a reference (called an 'out parameter' by Unreal Engine as the changes made are persistent).
	* Choose whether the weapon should ignore itself.
	* Remaining parameters are self-explanatory and come with default values - box trace and hit result colours, hit result draw duration (if we choose to have one).
	*/
	UKismetSystemLibrary::BoxTraceSingle(
		this, 
		Start, 
		End, 
		BoxTraceExtent, 
		BoxTraceStart->GetComponentRotation(), 
		ETraceTypeQuery::TraceTypeQuery1, 
		false, 
		ActorsToIgnore, 
		bShowBoxDebug ? EDrawDebugTrace::ForDuration : EDrawDebugTrace::None, // If bShowBoxDebug is true, show debug trace for duration, otherwise return none.
		BoxHit, 
		true
	);
	IgnoreActors.AddUnique(BoxHit.GetActor()); // This will add the actor to ActorsToIgnore in the above for loop.
}
