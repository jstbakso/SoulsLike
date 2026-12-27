#include "Items/SoulWeaponPickup.h"

#include "Components/StaticMeshComponent.h"
#include "Core/SoulStatics.h"
#include "Interfaces/SoulInteractInterface.h"
#include "Items/SoulWeaponData.h"
#include "Kismet/GameplayStatics.h"

void ASoulWeaponPickup::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	UStaticMeshComponent* Mesh = SoulStatics::FindComponent<UStaticMeshComponent>(*this, TEXT("StaticMesh"));
	if (Mesh && WeaponData)
	{
		Mesh->SetStaticMesh(WeaponData->StaticMesh);
	}
}

void ASoulWeaponPickup::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	if (UPrimitiveComponent* Trigger = SoulStatics::FindComponent<UPrimitiveComponent>(*this, TEXT("PickUp Trigger")))
	{
		Trigger->OnComponentBeginOverlap.AddUniqueDynamic(this, &ThisClass::HandleTriggerOverlap);
	}
}

void ASoulWeaponPickup::HandleTriggerOverlap(UPrimitiveComponent*, AActor* OtherActor, UPrimitiveComponent*, int32, bool, const FHitResult&)
{
	if (OtherActor && OtherActor->Implements<USoulInteractInterface>())
	{
		ISoulInteractInterface::Execute_PickUpWeapon(OtherActor, WeaponData);
		UGameplayStatics::PlaySoundAtLocation(this, EquipSound, GetActorLocation());
		Destroy();
	}
}
