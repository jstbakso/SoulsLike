#pragma once

#include "Components/ActorComponent.h"
#include "SoulBossComponent.generated.h"

class ASoulEnemy;
class UAnimMontage;
class UPrimitiveComponent;
class USceneComponent;
class USoulHealthWidget;

/**
 * BP_Enemy_Boss의 이벤트 그래프를 옮긴 컴포넌트.
 * 플레이어가 TriggerArea에 들어오면 보스 체력바를 띄우고 한 번 포효한다.
 */
UCLASS(ClassGroup = (Soul), meta = (BlueprintSpawnableComponent))
class SOULLIKE_API USoulBossComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	USoulBossComponent();

	virtual void InitializeComponent() override;

protected:
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UPROPERTY(EditDefaultsOnly, Category = "Soul|Boss")
	TObjectPtr<UAnimMontage> BattleCryMontage;

	UPROPERTY(EditDefaultsOnly, Category = "Soul|Boss")
	TSubclassOf<USoulHealthWidget> HealthWidgetClass;

	/**
	 * 끄면 원본처럼 검 판정 위치를 스폰 지점에 고정하고, 켜면 매 프레임 보스를 따라간다.
	 * 켤 때는 BP_Enemy_Boss의 TraceRadius(400)도 함께 줄여야 한다.
	 */
	UPROPERTY(EditDefaultsOnly, Category = "Soul|Boss")
	bool bTracePositionsFollowBoss = false;

private:
	UFUNCTION()
	void HandleTriggerOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	void UpdateTracePositions() const;
	void ConnectHealthBar();

	UPROPERTY(Transient)
	TObjectPtr<ASoulEnemy> Boss;

	UPROPERTY(Transient)
	TObjectPtr<USceneComponent> TraceStart;

	UPROPERTY(Transient)
	TObjectPtr<USceneComponent> TraceEnd;

	UPROPERTY(Transient)
	TObjectPtr<USoulHealthWidget> HealthWidget;

	bool bBattleCryPlayed = false;
};
