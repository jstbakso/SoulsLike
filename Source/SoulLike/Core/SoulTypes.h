#pragma once

#include "CoreMinimal.h"
#include "SoulTypes.generated.h"

/** E_Stats 대응 */
UENUM(BlueprintType)
enum class ESoulStat : uint8
{
	Health,
	Stamina
};

/** E_MovementDirection 대응 */
UENUM(BlueprintType)
enum class ESoulMovementDirection : uint8
{
	Forward,
	Left,
	Back,
	Right
};
