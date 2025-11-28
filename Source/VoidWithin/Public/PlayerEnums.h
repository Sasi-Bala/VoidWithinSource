#pragma once

#include "CoreMinimal.h"

UENUM(BlueprintType)
enum class PlayerGuns:uint8
{
	None,
	SGun,
	FireGun,
	TripleBlaster
	
};

UENUM(BlueprintType)
enum class GunState:uint8
{
	Primary,
	Secondary
	
};

UENUM(BlueprintType)
enum class PlayerMovementStates:uint8
{
	Walking,
	Grapling,
	Grinding,
	Sliding,
	WallRunning,
	Dashing,
	Jumping
	
};

UENUM(BlueprintType)
enum class EGrantDifficultyOptions : uint8
{
	Beginner,
	Casual,
	Standard,
	Veteran,
	Nightmare,
	Inferno
};
