
#pragma once

#include "CoreMinimal.h"


UENUM(BlueprintType)
enum class BrokenJawBaseStates:uint8
{
	Armed,
	UnArmed
	
};

UENUM(BlueprintType)
enum class BrokenJawRange:uint8
{
	Melee,
	Ranged
};

UENUM(BlueprintType)
enum class BrokenJawArms:uint8
{
	None,
	Both,
	Single
};