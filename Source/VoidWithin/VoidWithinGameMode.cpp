// Copyright Epic Games, Inc. All Rights Reserved.

#include "VoidWithinGameMode.h"
#include "VoidWithinCharacter.h"
#include "UObject/ConstructorHelpers.h"

AVoidWithinGameMode::AVoidWithinGameMode()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
}
