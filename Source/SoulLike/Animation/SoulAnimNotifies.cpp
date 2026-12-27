#include "Animation/SoulAnimNotifies.h"

#include "Camera/CameraShakeBase.h"
#include "Camera/PlayerCameraManager.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/PlayerController.h"
#include "Interfaces/SoulDamageInterface.h"
#include "Kismet/GameplayStatics.h"
#include "Player/SoulPlayerCharacter.h"

namespace
{
	AActor* GetDamageOwner(const USkeletalMeshComponent* MeshComp)
	{
		AActor* Owner = MeshComp ? MeshComp->GetOwner() : nullptr;
		return Owner && Owner->Implements<USoulDamageInterface>() ? Owner : nullptr;
	}

	void StartShake(const APlayerController* PlayerController, const TSubclassOf<UCameraShakeBase> ShakeClass, const ECameraShakePlaySpace PlaySpace)
	{
		if (PlayerController && PlayerController->PlayerCameraManager && ShakeClass)
		{
			PlayerController->PlayerCameraManager->StartCameraShake(ShakeClass, 1.f, PlaySpace);
		}
	}
}

void UAnimNotifyState_SoulDamage::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);
	if (AActor* Owner = GetDamageOwner(MeshComp))
	{
		ISoulDamageInterface::Execute_BeginSwordTrace(Owner);
	}
}

void UAnimNotifyState_SoulDamage::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);
	if (AActor* Owner = GetDamageOwner(MeshComp))
	{
		ISoulDamageInterface::Execute_EndSwordTrace(Owner);
	}
}

void UAnimNotify_SoulPointDamage::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);
	if (AActor* Owner = GetDamageOwner(MeshComp))
	{
		ISoulDamageInterface::Execute_PointDamageTrace(Owner);
	}
}

void UAnimNotify_SoulPlayerCameraShake::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);
	if (const ASoulPlayerCharacter* Player = MeshComp ? Cast<ASoulPlayerCharacter>(MeshComp->GetOwner()) : nullptr)
	{
		StartShake(Player->GetController<APlayerController>(), ShakeClass, ECameraShakePlaySpace::CameraLocal);
	}
}

void UAnimNotify_SoulWorldCameraShake::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);
	StartShake(UGameplayStatics::GetPlayerController(MeshComp, 0), ShakeClass, ECameraShakePlaySpace::World);
}
