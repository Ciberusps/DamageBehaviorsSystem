// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "NativeGameplayTags.h"

namespace DBSGameplayTags
{
    // Damage Types
    DAMAGEBEHAVIORSSYSTEM_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_DamageBehaviors_Default);

    // Sources. Only ThisActor is owned by the plugin; other source leaves are declared by the project.
    // The leaf matches the legacy string source name (DEFAULT_DAMAGE_BEHAVIOR_SOURCE).
    DAMAGEBEHAVIORSSYSTEM_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_DamageBehaviors_Source_ThisActor);
};
