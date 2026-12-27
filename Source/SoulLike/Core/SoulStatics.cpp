#include "Core/SoulStatics.h"

#include "SoulLike.h"
#include "Components/SkeletalMeshComponent.h"
#include "Kismet/KismetSystemLibrary.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraSystem.h"
#include "PlayMontageCallbackProxy.h"

UActorComponent* SoulStatics::FindComponentByName(const AActor& Actor, const FName Name, const UClass* Class)
{
	for (UActorComponent* Component : Actor.GetComponents())
	{
		if (Component && Component->GetFName() == Name && Component->IsA(Class))
		{
			return Component;
		}
	}

	UE_LOG(LogSoulLike, Warning, TEXT("%s: '%s' (%s) 컴포넌트를 찾을 수 없습니다."), *Actor.GetName(), *Name.ToString(), *Class->GetName());
	return nullptr;
}

UPlayMontageCallbackProxy* SoulStatics::PlayMontage(USkeletalMeshComponent* Mesh, UAnimMontage* Montage, const float PlayRate)
{
	return UPlayMontageCallbackProxy::CreateProxyObjectForPlayMontage(Mesh, Montage, PlayRate);
}

bool SoulStatics::TracePawn(const UObject* Context, const FVector& Start, const FVector& End, const float Radius, const bool bDrawDebug, const float DrawTime, FHitResult& OutHit)
{
	const TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes = { UEngineTypes::ConvertToObjectType(ECC_Pawn) };
	return UKismetSystemLibrary::SphereTraceSingleForObjects(
		Context, Start, End, Radius, ObjectTypes, false, TArray<AActor*>(),
		bDrawDebug ? EDrawDebugTrace::ForDuration : EDrawDebugTrace::None,
		OutHit, true, FLinearColor::Red, FLinearColor::Green, DrawTime);
}

void SoulStatics::SpawnRandomEffect(const UObject* Context, const TArray<TObjectPtr<UNiagaraSystem>>& Effects, const FVector& Location)
{
	if (Effects.IsEmpty())
	{
		return;
	}

	UNiagaraFunctionLibrary::SpawnSystemAtLocation(
		Context, Effects[FMath::RandHelper(Effects.Num())], Location, FRotator::ZeroRotator, FVector(2.0),
		true, true, ENCPoolMethod::AutoRelease);
}
