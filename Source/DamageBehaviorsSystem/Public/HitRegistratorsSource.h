// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CapsuleHitRegistrator.h"
#include "HitRegistratorsSource.generated.h"


USTRUCT(BlueprintType)
struct FDBSHitRegistratorsSource
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString SourceName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FGameplayTag SourceTag;

	UPROPERTY()
	AActor* Actor = nullptr;

	UPROPERTY()
	TArray<UCapsuleHitRegistrator*> CapsuleHitRegistrators;
};

USTRUCT(BlueprintType)
struct FDBSHitRegistratorsToActivateSource
{
	GENERATED_BODY()

	FDBSHitRegistratorsToActivateSource() = default;
	FDBSHitRegistratorsToActivateSource(
		FString SourceName_In, TArray<FString> HitRegistratorsNames_In)
		: SourceName(SourceName_In), HitRegistratorsNames(HitRegistratorsNames_In) {};

	// Legacy string identity of the source. Used when SourceTag is not set.
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString SourceName;

	// Tag identity of the source. When set (and the runtime source has a tag), it replaces SourceName matching.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(Categories="DamageBehaviors.Source"))
	FGameplayTag SourceTag;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FString> HitRegistratorsNames = {};

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(Categories="DamageBehaviors.HitBox"))
	FGameplayTagContainer HitRegistratorTags;

	// Tag-first: when both sides carry a tag, only the tag is compared; otherwise the legacy names.
	bool MatchesSource(const FDBSHitRegistratorsSource& Source) const
	{
		if (SourceTag.IsValid() && Source.SourceTag.IsValid())
		{
			return SourceTag.MatchesTagExact(Source.SourceTag);
		}
		// Plain equality, as before tags existed.
		return SourceName == Source.SourceName;
	}

	bool operator==(const FString& SourceName_In) const
	{
		return SourceName == SourceName_In;
	}
};
