// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "IPoolableActor.generated.h"

// This class does not need to be modified.
UINTERFACE(NotBlueprintable)
class UIPoolableActor : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class VOIDWITHIN_API IIPoolableActor
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	UFUNCTION(BlueprintCallable)
	virtual  void OnActivateFromPool()=0;
	UFUNCTION(BlueprintCallable)
	virtual void OnDeactivateToPool()=0;
};
