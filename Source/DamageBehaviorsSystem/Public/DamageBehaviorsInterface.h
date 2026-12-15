// Pavel Penkov 2025 All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "DamageBehaviorsInterface.generated.h"

class UDamageBehaviorsComponent;

UINTERFACE(MinimalAPI, BlueprintType)
class UDamageBehaviorsInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * Tells DamageBehaviorsSystem where an actor's DamageBehaviorsComponent lives.
 * Implementing it is optional: actors without the interface are resolved with FindComponentByClass.
 * Override only when the component is not on the actor itself (e.g. on the owner or a controller).
 *
 * The function is not called GetDamageBehaviorsComponent on purpose - several project classes already
 * declare a non-virtual getter with that name, which would collide when they implement the interface.
 */
class DAMAGEBEHAVIORSSYSTEM_API IDamageBehaviorsInterface
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category="DamageBehaviors")
	UDamageBehaviorsComponent* ResolveDamageBehaviorsComponent() const;
	virtual UDamageBehaviorsComponent* ResolveDamageBehaviorsComponent_Implementation() const;
};
