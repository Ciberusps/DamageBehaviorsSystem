// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "DamageBehaviorsSystemBlueprintLibrary.generated.h"

class UDamageBehaviorsComponent;

UCLASS()
class DAMAGEBEHAVIORSSYSTEM_API UDamageBehaviorsSystemBlueprintLibrary : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintPure, Category = "UnrealHelperLibrary")
    static AActor* GetTopmostAttachedActor(AActor* Actor_In);

    // DamageBehaviorsComponent of the actor: IDamageBehaviorsInterface when implemented and non-null,
    // otherwise FindComponentByClass on the actor.
    UFUNCTION(BlueprintPure, Category = "DamageBehaviors")
    static UDamageBehaviorsComponent* FindDamageBehaviorsComponent(AActor* Actor);
};
