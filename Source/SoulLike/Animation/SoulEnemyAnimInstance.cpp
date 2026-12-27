#include "Animation/SoulEnemyAnimInstance.h"

#include "GameFramework/Pawn.h"
#include "KismetAnimationLibrary.h"

void USoulEnemyAnimInstance::NativeUpdateAnimation(const float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	if (const APawn* Pawn = TryGetPawnOwner())
	{
		const FVector Velocity = Pawn->GetVelocity();
		Speed = static_cast<float>(Velocity.Size());
		Direction = UKismetAnimationLibrary::CalculateDirection(Velocity, Pawn->GetActorRotation());
	}
}
