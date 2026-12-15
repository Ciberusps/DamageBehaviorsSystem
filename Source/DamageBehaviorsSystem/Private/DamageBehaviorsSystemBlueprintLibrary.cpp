// Fill out your copyright notice in the Description page of Project Settings.


#include "DamageBehaviorsSystemBlueprintLibrary.h"

#include "DamageBehaviorsComponent.h"
#include "DamageBehaviorsInterface.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(DamageBehaviorsSystemBlueprintLibrary)

AActor* UDamageBehaviorsSystemBlueprintLibrary::GetTopmostAttachedActor(AActor* Actor_In)
{
	AActor* Current = Actor_In;
	// Loop until there is no longer an AttachParent
	while (AActor* Parent = Current->GetAttachParentActor())
	{
		Current = Parent;
	}
	return Current;
}

UDamageBehaviorsComponent* UDamageBehaviorsSystemBlueprintLibrary::FindDamageBehaviorsComponent(AActor* Actor)
{
	if (!IsValid(Actor))
	{
		return nullptr;
	}

	// A Blueprint that implements the interface without overriding the function returns null from Execute_,
	// so null falls through to the plain lookup instead of meaning "no component".
	if (Actor->GetClass()->ImplementsInterface(UDamageBehaviorsInterface::StaticClass()))
	{
		if (UDamageBehaviorsComponent* Component = IDamageBehaviorsInterface::Execute_ResolveDamageBehaviorsComponent(Actor))
		{
			return Component;
		}
	}

	return Actor->FindComponentByClass<UDamageBehaviorsComponent>();
}
