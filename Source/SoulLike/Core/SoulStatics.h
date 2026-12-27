#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

class UAnimMontage;
class UNiagaraSystem;
class UPlayMontageCallbackProxy;
class USkeletalMeshComponent;

/** 플레이어와 적이 함께 쓰는 헬퍼 모음 */
namespace SoulStatics
{
	/** 블루프린트에서 배치한 컴포넌트를 이름으로 찾는다. 없으면 경고를 남긴다. */
	SOULLIKE_API UActorComponent* FindComponentByName(const AActor& Actor, FName Name, const UClass* Class);

	template <typename T>
	T* FindComponent(const AActor& Actor, FName Name)
	{
		return Cast<T>(FindComponentByName(Actor, Name, T::StaticClass()));
	}

	/** 블루프린트의 Play Montage 노드와 같은 동작 (완료/중단/노티파이 콜백 제공) */
	SOULLIKE_API UPlayMontageCallbackProxy* PlayMontage(USkeletalMeshComponent* Mesh, UAnimMontage* Montage, float PlayRate = 1.f);

	/** Pawn 오브젝트 타입만 검사하는 구체 트레이스. Context가 속한 액터는 무시한다. */
	SOULLIKE_API bool TracePawn(const UObject* Context, const FVector& Start, const FVector& End, float Radius, bool bDrawDebug, float DrawTime, FHitResult& OutHit);

	/** 배열에서 하나를 골라 피격 이펙트를 재생한다. */
	SOULLIKE_API void SpawnRandomEffect(const UObject* Context, const TArray<TObjectPtr<UNiagaraSystem>>& Effects, const FVector& Location);
}
