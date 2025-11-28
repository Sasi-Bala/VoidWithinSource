// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include"DamageSystemVars.h"
#include "UObject/Interface.h"
#include "IDamagable.generated.h"

// This class does not need to be modified.
UINTERFACE()
class UIDamagable : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class VOIDWITHIN_API IIDamagable
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	
	
	

	
	virtual void DamageToEnemy(FDamageToEnemyInfo) = 0; // Pure virtual function
};
