// Pavel Penkov 2025 All Rights Reserved.

#include "DamageBehaviorsInterface.h"

#include "DamageBehaviorsComponent.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(DamageBehaviorsInterface)

UDamageBehaviorsComponent* IDamageBehaviorsInterface::ResolveDamageBehaviorsComponent_Implementation() const
{
	const AActor* Actor = Cast<AActor>(this);
	return Actor ? Actor->FindComponentByClass<UDamageBehaviorsComponent>() : nullptr;
}
