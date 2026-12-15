// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"
#include "DBSSourceFinder.h"
#include "DamageBehaviorsSource.generated.h"

/**
 * LEGACY: global source evaluator, registered in DamageBehaviorsSystemSettings::DamageBehaviorsSourcesEvaluators.
 * Kept working for existing content. New sources: UDBSSourceFinder + FDBSSourceDef on the component or in a UDBSSourcesDataAsset.
 */
// TODO: move to DamageBehaviorsSystem settings and instantiate only once
UCLASS(Blueprintable, BlueprintType)
class DAMAGEBEHAVIORSSYSTEM_API UDamageBehaviorsSourceEvaluator : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString SourceName;

	// Optional tag identity of this source. When set, the source is also found by tag (e.g. ANS TargetSourceTags).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(Categories="DamageBehaviors.Source"))
	FGameplayTag SourceTag;

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	AActor* GetActorWithDamageBehaviors(AActor* OwnerActor) const;
};

/**
 * Declares one source of a DamageBehaviorsComponent: an identity (tag and/or legacy name) and how to find its actor.
 * Used in UDamageBehaviorsComponent::AdditionalSources and UDBSSourcesDataAsset::Sources.
 */
USTRUCT(BlueprintType)
struct DAMAGEBEHAVIORSSYSTEM_API FDBSSourceDef
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Source", meta=(Categories="DamageBehaviors.Source"))
	FGameplayTag SourceTag;

	// Legacy string name of the same source (e.g. "RightHandWeapon"). Lets old notifies, string Invoke calls and
	// HitRegistratorsToActivate rows that still use names reach this source. Leave empty for tag-only sources.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Source")
	FString LegacySourceName;

	// How to find the source actor. Called on the class default object.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Source")
	TSubclassOf<UDBSSourceFinder> FinderClass;

	// Alternative to FinderClass: reuse an existing legacy evaluator class, called on its default object.
	// Ignored when FinderClass is set.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Source", meta=(EditCondition="FinderClass == nullptr"))
	TSubclassOf<UDamageBehaviorsSourceEvaluator> LegacyEvaluatorClass;

	bool HasIdentity() const { return SourceTag.IsValid() || !LegacySourceName.IsEmpty(); }
};

USTRUCT(BlueprintType)
struct DAMAGEBEHAVIORSSYSTEM_API FDamageBehaviorsSource
{
	GENERATED_BODY()

	FDamageBehaviorsSource() = default;
	FDamageBehaviorsSource(FString SourceName_In, AActor* OwnerActor_In, class UDamageBehaviorsSourceEvaluator* Evaluator_In);
	FDamageBehaviorsSource(const FDBSSourceDef& Def, AActor* OwnerActor_In);

	// Legacy string identity. Empty for tag-only sources.
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString SourceName;

	// Tag identity. Invalid for sources that only have a legacy name.
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FGameplayTag SourceTag;

	AActor* GetSourceActor() const;

	class UDamageBehaviorsComponent* GetDamageBehaviorsComponent() const;

	// Legacy instanced evaluator (global settings registry).
	UPROPERTY()
	class UDamageBehaviorsSourceEvaluator* Evaluator = nullptr;

	// Class-default resolvers, see FDBSSourceDef.
	UPROPERTY()
	TSubclassOf<UDBSSourceFinder> FinderClass;
	UPROPERTY()
	TSubclassOf<UDamageBehaviorsSourceEvaluator> LegacyEvaluatorClass;

	bool MatchesName(const FString& Name) const { return !Name.IsEmpty() && SourceName == Name; }
	bool MatchesTag(const FGameplayTag& Tag) const { return Tag.IsValid() && SourceTag.MatchesTagExact(Tag); }
	bool HasSameIdentity(const FDamageBehaviorsSource& Other) const { return MatchesTag(Other.SourceTag) || MatchesName(Other.SourceName); }
	// Stable key of this source: tag when set, otherwise the legacy name.
	FString GetIdentityKey() const { return SourceTag.IsValid() ? SourceTag.ToString() : SourceName; }

	bool operator==(const FDamageBehaviorsSource& Other) const
	{
		return SourceName == Other.SourceName;
	}
	bool operator==(const FString& Other) const
	{
		return SourceName == Other;
	}

private:
	UPROPERTY()
	TWeakObjectPtr<AActor> OwnerActor;
};
