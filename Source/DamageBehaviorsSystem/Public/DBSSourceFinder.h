// Pavel Penkov 2025 All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "DBSSourceFinder.generated.h"

/**
 * Finds the actor behind a DamageBehaviors source (e.g. the weapon in the right hand).
 * Always called on the class default object - never instantiated, so it must not keep state.
 * There is no world on the CDO: take the world context from the Owner argument.
 */
UCLASS(Abstract, Blueprintable, BlueprintType, Const)
class DAMAGEBEHAVIORSSYSTEM_API UDBSSourceFinder : public UObject
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="DamageBehaviors")
	AActor* FindSource(AActor* Owner) const;
	virtual AActor* FindSource_Implementation(AActor* Owner) const;
};

/** Returns the owner itself. */
UCLASS(meta=(DisplayName="This Actor"))
class DAMAGEBEHAVIORSSYSTEM_API UDBSSourceFinder_ThisActor : public UDBSSourceFinder
{
	GENERATED_BODY()

public:
	virtual AActor* FindSource_Implementation(AActor* Owner) const override;
};
