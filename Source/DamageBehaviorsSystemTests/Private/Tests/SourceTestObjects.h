// Test doubles for DamageBehaviors sources.
#pragma once

#include "DamageBehaviorsInterface.h"
#include "DamageBehaviorsSource.h"
#include "DBSSourceFinder.h"
#include "GameFramework/Actor.h"
#include "UObject/UObjectIterator.h"
#include "SourceTestObjects.generated.h"

// Returns whatever the test points it at; the target lives in a static because finders run on the CDO.
UCLASS(NotBlueprintable)
class UDBSTestSourceFinder : public UDBSSourceFinder
{
	GENERATED_BODY()
public:
	static inline TWeakObjectPtr<AActor> Target;

	virtual AActor* FindSource_Implementation(AActor* Owner) const override { return Target.Get(); }
};

UCLASS(NotBlueprintable)
class UDBSTestLegacyEvaluator : public UDamageBehaviorsSourceEvaluator
{
	GENERATED_BODY()
public:
	static inline TWeakObjectPtr<AActor> Target;

	UDBSTestLegacyEvaluator() { SourceName = TEXT("TestLegacyHand"); }

	virtual AActor* GetActorWithDamageBehaviors_Implementation(AActor* OwnerActor) const override { return Target.Get(); }
};

// Its DamageBehaviorsComponent lives on another actor.
UCLASS(NotBlueprintable)
class ADBSTestRedirectActor : public AActor, public IDamageBehaviorsInterface
{
	GENERATED_BODY()
public:
	TWeakObjectPtr<UDamageBehaviorsComponent> Redirect;

	virtual UDamageBehaviorsComponent* ResolveDamageBehaviorsComponent_Implementation() const override { return Redirect.Get(); }
};

UCLASS()
class UDBSTestInvokeEndObserver : public UObject
{
	GENERATED_BODY()
public:
	int32 EndCount = 0;

	UFUNCTION()
	void OnEnd(bool bHitAnything) { ++EndCount; }
};

namespace DBSSourceTests
{
	template <typename T>
	int32 CountInstances()
	{
		int32 Count = 0;
		for (TObjectIterator<T> It; It; ++It)
		{
			if (!It->HasAnyFlags(RF_ClassDefaultObject | RF_ArchetypeObject))
			{
				++Count;
			}
		}
		return Count;
	}
}
