#pragma once

#include "Animation/AnimNotifies/AnimNotify.h"
#include "Animation/AnimNotifies/AnimNotifyState.h"
#include "SoulAnimNotifies.generated.h"

class UCameraShakeBase;

/** AN_Damage의 부모. 구간 동안 검 판정을 켠다. */
UCLASS()
class SOULLIKE_API UAnimNotifyState_SoulDamage : public UAnimNotifyState
{
	GENERATED_BODY()

public:
	virtual void NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference) override;
	virtual void NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) override;
};

/** AN_PointDamage의 부모. 내려찍기 판정을 한 번 실행한다. */
UCLASS()
class SOULLIKE_API UAnimNotify_SoulPointDamage : public UAnimNotify
{
	GENERATED_BODY()

public:
	virtual void Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) override;
};

/** AN_PlayerCameraShake의 부모. 플레이어 자신의 애니메이션일 때 카메라를 흔든다. */
UCLASS()
class SOULLIKE_API UAnimNotify_SoulPlayerCameraShake : public UAnimNotify
{
	GENERATED_BODY()

public:
	virtual void Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) override;

protected:
	UPROPERTY(EditAnywhere, Category = "Soul")
	TSubclassOf<UCameraShakeBase> ShakeClass;
};

/** AN_WorldCameraShake의 부모. 누구의 애니메이션이든 첫 번째 플레이어의 카메라를 흔든다. */
UCLASS()
class SOULLIKE_API UAnimNotify_SoulWorldCameraShake : public UAnimNotify
{
	GENERATED_BODY()

public:
	virtual void Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) override;

protected:
	UPROPERTY(EditAnywhere, Category = "Soul")
	TSubclassOf<UCameraShakeBase> ShakeClass;
};
