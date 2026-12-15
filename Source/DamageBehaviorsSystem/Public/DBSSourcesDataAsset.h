// Pavel Penkov 2025 All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "DamageBehaviorsSource.h"
#include "DBSSourcesDataAsset.generated.h"

/**
 * Reusable set of DamageBehaviors sources (e.g. "Player hands", "Unarmed", "Dual wield").
 * Assign to UDamageBehaviorsComponent::SourcesPreset. ThisActor is always available and must not be listed here.
 */
UCLASS(BlueprintType)
class DAMAGEBEHAVIORSSYSTEM_API UDBSSourcesDataAsset : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Sources", meta=(TitleProperty="SourceTag"))
	TArray<FDBSSourceDef> Sources;

#if WITH_EDITOR
	virtual EDataValidationResult IsDataValid(class FDataValidationContext& Context) const override;
#endif
};
