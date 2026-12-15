// Fill out your copyright notice in the Description page of Project Settings.


#include "DamageBehaviorsComponent.h"

#include "CapsuleHitRegistrator.h"
#include "DamageBehaviorsSource.h"
#include "DamageBehaviorsSystemSettings.h"
#include "DBSGameplayTags.h"
#include "DBSSourcesDataAsset.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(DamageBehaviorsComponent)

DEFINE_LOG_CATEGORY(LogDamageBehaviorsSystem);

void UDamageBehaviorsComponent::BeginPlay()
{
	Super::BeginPlay();

	Init();
}

AActor* UDamageBehaviorsComponent::GetOwningActor_Implementation() const
{
    return GetOwner();
}

void UDamageBehaviorsComponent::Init_Implementation()
{
    OwnerActor = GetOwningActor();

	PrepareDamageBehaviorsSources();

	const TArray<FDBSHitRegistratorsSource> HitRegistratorsSources = BuildHitRegistratorsSources();
	bSourcesInitialized = true;

	// Now activate the ones that need to start active
	for (UDamageBehavior* DamageBehavior : DamageBehaviorsList)
	{
		if (!DamageBehavior) continue;

		DamageBehavior->Init(
			GetOwningActor(),
			HitRegistratorsSources
		);

		// if (DamageBehavior->bAutoHandleDamage)
		// {
		DamageBehavior->OnHitRegistered.AddUniqueDynamic(this, &ThisClass::DefaultOnHitAnything);
		// }
		if (DamageBehavior->bInvokeDamageBehaviorOnStart)
		{
			TArray<FGameplayTag> BehaviorTags;
			DamageBehavior->Tags.GetGameplayTagArray(BehaviorTags);
			if (BehaviorTags.Num() > 0)
			{
				InvokeDamageBehaviorByTag(BehaviorTags[0], true, {}, {});
			}
			else
			{
				InvokeDamageBehavior(DamageBehavior->Description, true, {}, {});
			}
		}
	}
}

void UDamageBehaviorsComponent::InvokeDamageBehavior(
	const FString DamageBehaviorName,
	const bool bShouldActivate,
	const TArray<FString>& DamageBehaviorsSourcesToUse,
	const FInstancedStruct& Payload
)
{
	if (DamageBehaviorName.IsEmpty())
	{
		UE_LOG(LogDamageBehaviorsSystem, Warning, TEXT("UDamageBehaviorsComponent::InvokeDamageBehavior() called with empty DamageBehaviorName"));
		return;
	}

	InvokeDamageBehaviorInternal(DamageBehaviorName, FGameplayTag(), bShouldActivate, &DamageBehaviorsSourcesToUse, nullptr, Payload);
}

void UDamageBehaviorsComponent::InvokeDamageBehaviorByTag(
	const FGameplayTag DamageBehaviorTag,
	const bool bShouldActivate,
	const TArray<FString>& DamageBehaviorsSourcesToUse,
	const FInstancedStruct& Payload
)
{
	if (!DamageBehaviorTag.IsValid())
	{
		UE_LOG(LogDamageBehaviorsSystem, Warning, TEXT("UDamageBehaviorsComponent::InvokeDamageBehaviorByTag() called with invalid DamageBehaviorTag"));
		return;
	}

	InvokeDamageBehaviorInternal(FString(), DamageBehaviorTag, bShouldActivate, &DamageBehaviorsSourcesToUse, nullptr, Payload);
}

void UDamageBehaviorsComponent::InvokeDamageBehaviorByTagFromSources(
	const FGameplayTag DamageBehaviorTag,
	const bool bShouldActivate,
	const FGameplayTagContainer& SourceTags,
	const FInstancedStruct& Payload
)
{
	if (!DamageBehaviorTag.IsValid())
	{
		UE_LOG(LogDamageBehaviorsSystem, Warning, TEXT("UDamageBehaviorsComponent::InvokeDamageBehaviorByTagFromSources() called with invalid DamageBehaviorTag"));
		return;
	}

	InvokeDamageBehaviorInternal(FString(), DamageBehaviorTag, bShouldActivate, nullptr, &SourceTags, Payload);
}

void UDamageBehaviorsComponent::InvokeDamageBehaviorInternal(
	const FString& DamageBehaviorName,
	const FGameplayTag& DamageBehaviorTag,
	const bool bShouldActivate,
	const TArray<FString>* SourceNames,
	const FGameplayTagContainer* SourceTags,
	const FInstancedStruct& Payload
)
{
	if (!DamageBehaviorTag.IsValid() && DamageBehaviorName.IsEmpty())
	{
		UE_LOG(LogDamageBehaviorsSystem, Warning, TEXT("UDamageBehaviorsComponent::InvokeDamageBehaviorInternal() called without DamageBehaviorTag and DamageBehaviorName"));
		return;
	}

	// Create local copies to ensure value stability while forwarding
	const FString LocalDamageBehaviorName = DamageBehaviorName;
	const FGameplayTag LocalDamageBehaviorTag = DamageBehaviorTag;

	const bool bHasSourceNames = SourceNames && SourceNames->Num() > 0;
	const bool bHasSourceTags = SourceTags && !SourceTags->IsEmpty();
	if (!bHasSourceNames && !bHasSourceTags)
	{
		InvokeOnThisActor(LocalDamageBehaviorName, LocalDamageBehaviorTag, bShouldActivate, Payload);
		return;
	}

	// Legacy string sources, in the given order
	if (bHasSourceNames)
	{
		const TArray<FString> LocalSourceNames = *SourceNames;
		for (const FString& SourceName : LocalSourceNames)
		{
			if (SourceName == DEFAULT_DAMAGE_BEHAVIOR_SOURCE)
			{
				InvokeOnThisActor(LocalDamageBehaviorName, LocalDamageBehaviorTag, bShouldActivate, Payload);
			}
			else if (const FDamageBehaviorsSource* Source = FindSourceByName(SourceName))
			{
				InvokeOnSource(*Source, LocalDamageBehaviorName, LocalDamageBehaviorTag, bShouldActivate, Payload);
			}
		}
	}

	// Tag sources
	if (bHasSourceTags)
	{
		const FGameplayTagContainer LocalSourceTags = *SourceTags;
		for (const FGameplayTag& SourceTag : LocalSourceTags)
		{
			if (SourceTag.MatchesTagExact(DBSGameplayTags::TAG_DamageBehaviors_Source_ThisActor))
			{
				InvokeOnThisActor(LocalDamageBehaviorName, LocalDamageBehaviorTag, bShouldActivate, Payload);
			}
			else if (const FDamageBehaviorsSource* Source = FindSourceByTag(SourceTag))
			{
				InvokeOnSource(*Source, LocalDamageBehaviorName, LocalDamageBehaviorTag, bShouldActivate, Payload);
			}
			else
			{
				UE_LOG(LogDamageBehaviorsSystem, Verbose, TEXT("UDamageBehaviorsComponent::InvokeDamageBehaviorInternal() source \"%s\" not found on %s"), *SourceTag.ToString(), *GetNameSafe(GetOwner()));
			}
		}
	}
}

void UDamageBehaviorsComponent::InvokeOnThisActor(
	const FString& DamageBehaviorName,
	const FGameplayTag& DamageBehaviorTag,
	const bool bShouldActivate,
	const FInstancedStruct& Payload
)
{
	UDamageBehavior* DamageBehavior = DamageBehaviorTag.IsValid()
		? GetDamageBehaviorByTag(DamageBehaviorTag)
		: GetDamageBehavior(DamageBehaviorName);
	if (!DamageBehavior)
	{
		auto CVarDBSHitBoxes = IConsoleManager::Get().FindConsoleVariable(TEXT("DamageBehaviorsSystem.HitBoxes"));
		const bool bIsDebugEnabled = CVarDBSHitBoxes ? CVarDBSHitBoxes->GetBool() : false;
		if (bIsDebugEnabled)
		{
			UE_LOG(LogDamageBehaviorsSystem, Warning, TEXT("UDamageBehaviorsComponent DamageBehavior \"%s\" not found on character looking for weapon"),
				DamageBehaviorTag.IsValid() ? *DamageBehaviorTag.ToString() : *DamageBehaviorName);
		}
		return;
	}

	// A new window picks up the current equipment. An open window keeps its capsules (refresh is refused while active).
	if (bShouldActivate && bSourcesInitialized && !DamageBehavior->IsActive())
	{
		DamageBehavior->RefreshHitRegistratorsSources(BuildHitRegistratorsSources());
	}

	DamageBehavior->MakeActive(bShouldActivate, Payload);
}

namespace
{
	// "DmgBehDefault" and DamageBehaviors.Default name the same behavior (see GetDamageBehavior / GetDamageBehaviorByTag),
	// so a window opened by one must be closable by the other.
	FString MakeBehaviorKey(const FString& DamageBehaviorName, const FGameplayTag& DamageBehaviorTag)
	{
		if (DamageBehaviorTag.MatchesTagExact(DBSGameplayTags::TAG_DamageBehaviors_Default)
			|| (!DamageBehaviorTag.IsValid() && DamageBehaviorName == TEXT("DmgBehDefault")))
		{
			return TEXT("default");
		}
		return DamageBehaviorTag.IsValid()
			? FString::Printf(TEXT("tag:%s"), *DamageBehaviorTag.ToString())
			: FString::Printf(TEXT("name:%s"), *DamageBehaviorName);
	}
}

void UDamageBehaviorsComponent::InvokeOnSource(
	const FDamageBehaviorsSource& Source,
	const FString& DamageBehaviorName,
	const FGameplayTag& DamageBehaviorTag,
	const bool bShouldActivate,
	const FInstancedStruct& Payload
)
{
	const FString SourceKey = Source.GetIdentityKey();
	const FString Key = SourceKey + TEXT("|") + MakeBehaviorKey(DamageBehaviorName, DamageBehaviorTag);
	int32 OpenIdx = ActiveForwards.IndexOfByPredicate([&](const FDBSActiveForward& Forward) { return Forward.Key == Key; });
	if (OpenIdx == INDEX_NONE)
	{
		OpenIdx = ActiveForwards.IndexOfByPredicate([&](const FDBSActiveForward& Forward)
		{
			return Forward.SourceKey == SourceKey && (DamageBehaviorTag.IsValid()
				? Forward.BehaviorTags.HasTagExact(DamageBehaviorTag)
				: !DamageBehaviorName.IsEmpty() && Forward.BehaviorName == DamageBehaviorName);
		});
	}

	if (OpenIdx != INDEX_NONE)
	{
		FDBSActiveForward& Forward = ActiveForwards[OpenIdx];
		UDamageBehavior* OpenedBehavior = Forward.Behavior.Get();
		if (!bShouldActivate)
		{
			// Retain the identity until the next successful Begin. Duplicate End calls must not resolve new equipment.
			if (Forward.bClosed) return;
			Forward.bClosed = true;
			Forward.Behavior.Reset();
			if (IsValid(OpenedBehavior)) OpenedBehavior->MakeActive(false, Payload);
			return;
		}
		if (!Forward.bClosed && IsValid(OpenedBehavior) && OpenedBehavior->IsActive()) return;
	}

	UDamageBehaviorsComponent* TargetComponent = Source.GetDamageBehaviorsComponent();
	if (!IsValid(TargetComponent) || TargetComponent == this) return;

	if (bShouldActivate)
	{
		UDamageBehavior* TargetBehavior = DamageBehaviorTag.IsValid()
			? TargetComponent->GetDamageBehaviorByTag(DamageBehaviorTag)
			: TargetComponent->GetDamageBehavior(DamageBehaviorName);
		if (IsValid(TargetBehavior))
		{
			FDBSActiveForward& Forward = OpenIdx == INDEX_NONE ? ActiveForwards.AddDefaulted_GetRef() : ActiveForwards[OpenIdx];
			Forward.Key = Key;
			Forward.SourceKey = SourceKey;
			Forward.Behavior = TargetBehavior;
			Forward.BehaviorName = TargetBehavior->Description;
			Forward.BehaviorTags = TargetBehavior->Tags;
			Forward.bClosed = false;
		}
	}

	// Forward only into ThisActor, never into another forwarding source. A first End with no matching record keeps the legacy path.
	TargetComponent->InvokeOnThisActor(DamageBehaviorName, DamageBehaviorTag, bShouldActivate, Payload);
}

const FDamageBehaviorsSource* UDamageBehaviorsComponent::FindSourceByName(const FString& SourceName) const
{
	return DamageBehaviorsSources.FindByKey(SourceName);
}

const FDamageBehaviorsSource* UDamageBehaviorsComponent::FindSourceByTag(const FGameplayTag& SourceTag) const
{
	return DamageBehaviorsSources.FindByPredicate([&](const FDamageBehaviorsSource& Source) { return Source.MatchesTag(SourceTag); });
}

UDamageBehavior* UDamageBehaviorsComponent::GetDamageBehavior(const FString Name) const
{
	TObjectPtr<UDamageBehavior> const* DamageBehaviorSearch = DamageBehaviorsList.FindByPredicate(
		[&](const UDamageBehavior* Behavior)
		{
			if (!Behavior)
			{
				return false;
			}
			if (Behavior->Description == Name)
			{
				return true;
			}

			if (
				Name == TEXT("DmgBehDefault") &&
				Behavior->Tags.HasTagExact(DBSGameplayTags::TAG_DamageBehaviors_Default)
			)
			{
				return true;
			}

			return false;
		});
	return DamageBehaviorSearch ? *DamageBehaviorSearch : nullptr;
}

UDamageBehavior* UDamageBehaviorsComponent::GetDamageBehaviorByTag(const FGameplayTag Tag) const
{
	if (!Tag.IsValid())
	{
		return nullptr;
	}

	TObjectPtr<UDamageBehavior> const* DamageBehaviorSearch = DamageBehaviorsList.FindByPredicate(
		[&](const UDamageBehavior* Behavior)
		{
			if (!Behavior)
			{
				return false;
			}

			if (Behavior->Tags.HasTagExact(Tag))
			{
				return true;
			}

			if (
				Tag == DBSGameplayTags::TAG_DamageBehaviors_Default &&
				Behavior->Description == TEXT("DmgBehDefault")
			)
			{
				return true;
			}

			return false;
		});

	return DamageBehaviorSearch ? *DamageBehaviorSearch : nullptr;
}

const TArray<FDBSHitRegistratorsSource> UDamageBehaviorsComponent::GetHitRegistratorsSources(
	TArray<UDamageBehaviorsSourceEvaluator*> SourceEvaluators_In
) const
{
	TArray<FDBSHitRegistratorsSource> Result = {};
	
	FDBSHitRegistratorsSource OwnerCapsulesSource = {};
	OwnerCapsulesSource.SourceName = DEFAULT_DAMAGE_BEHAVIOR_SOURCE;
	OwnerCapsulesSource.Actor = GetOwner();
	// TODO: don't need to find TMap only capsules is enough
	FindCapsuleHitRegistrators(OwnerCapsulesSource.Actor).GenerateValueArray(OwnerCapsulesSource.CapsuleHitRegistrators);
	Result.Add(OwnerCapsulesSource);

	const UDamageBehaviorsSystemSettings* DamageBehaviorsSystemSettings = GetDefault<UDamageBehaviorsSystemSettings>();
	
	// find capsules on additional DebugActors
	for (const UDamageBehaviorsSourceEvaluator* SourceEvaluator : SourceEvaluators_In)
	{
		if (SourceEvaluator)
		{
			// fill capsules
			FDBSHitRegistratorsSource CapsulesSource = {};
			CapsulesSource.SourceName = SourceEvaluator->SourceName;
			CapsulesSource.Actor = SourceEvaluator->GetActorWithDamageBehaviors(GetOwningActor());
			// TODO: don't need to find TMap only capsules is enough
			if (CapsulesSource.Actor)
			{
				FindCapsuleHitRegistrators(CapsulesSource.Actor).GenerateValueArray(CapsulesSource.CapsuleHitRegistrators);
				Result.Add(CapsulesSource);
			}
		}
	}

	return Result;
}

TArray<UDamageBehaviorsSourceEvaluator*> UDamageBehaviorsComponent::SpawnEvaluators()
{
    TArray<UDamageBehaviorsSourceEvaluator*> Result = {};

    const UDamageBehaviorsSystemSettings* DamageBehaviorsSystemSettings = GetDefault<UDamageBehaviorsSystemSettings>();
    if (!DamageBehaviorsSystemSettings)
    {
        return Result;
    }

    for (const TSubclassOf<UDamageBehaviorsSourceEvaluator>& DBSEvaluator : DamageBehaviorsSystemSettings->DamageBehaviorsSourcesEvaluators)
    {
        if (DBSEvaluator)
        {
            UDamageBehaviorsSourceEvaluator* Evaluator = NewObject<UDamageBehaviorsSourceEvaluator>(GetTransientPackage(), DBSEvaluator);
            if (Evaluator)
            {
                Result.Add(Evaluator);
            }
        }
    }
    DamageBehaviorsSourceEvaluators = Result;
    return Result;
}

void UDamageBehaviorsComponent::PrepareDamageBehaviorsSources()
{
	DamageBehaviorsSourceEvaluators.Reset();
	if (bUseLegacyGlobalEvaluators)
	{
		SpawnEvaluators();
	}
	DamageBehaviorsSources = BuildSourceDefinitions(true);
}

TArray<FDamageBehaviorsSource> UDamageBehaviorsComponent::BuildEffectiveSourceDefinitions() const
{
	return BuildSourceDefinitions(false);
}

TArray<FDamageBehaviorsSource> UDamageBehaviorsComponent::BuildSourceDefinitions(bool bUseEvaluatorInstances) const
{
	TArray<FDamageBehaviorsSource> Sources;
	AActor* SourceOwner = bUseEvaluatorInstances ? OwnerActor.Get() : nullptr;
	FDamageBehaviorsSource& ThisActorSource = Sources.Emplace_GetRef(DEFAULT_DAMAGE_BEHAVIOR_SOURCE, SourceOwner, nullptr);
	ThisActorSource.SourceTag = DBSGameplayTags::TAG_DamageBehaviors_Source_ThisActor;

	auto AddSource = [&](FDamageBehaviorsSource Source, const TCHAR* DeclaredIn)
	{
		if (Source.HasSameIdentity(Sources[0]))
		{
			if (bUseEvaluatorInstances)
			{
				UE_LOG(LogDamageBehaviorsSystem, Warning, TEXT("%s: ThisActor is always available and cannot be redefined in %s, ignored"), *GetPathNameSafe(this), DeclaredIn);
			}
			return;
		}
		if (const FDamageBehaviorsSource* Existing = Sources.FindByPredicate([&](const FDamageBehaviorsSource& Entry) { return Entry.HasSameIdentity(Source); }))
		{
			if (bUseEvaluatorInstances && Existing->SourceTag.IsValid() && Source.SourceTag.IsValid() && Existing->SourceTag != Source.SourceTag)
			{
				UE_LOG(LogDamageBehaviorsSystem, Warning, TEXT("%s: conflicting tags for source name '%s' in %s, keeping the higher-priority source"), *GetPathNameSafe(this), *Source.SourceName, DeclaredIn);
			}
			return;
		}
		Sources.Add(MoveTemp(Source));
	};
	auto AddDeclaredSource = [&](const FDBSSourceDef& Def, const TCHAR* DeclaredIn)
	{
		if (Def.HasIdentity())
		{
			AddSource(FDamageBehaviorsSource(Def, SourceOwner), DeclaredIn);
		}
		else if (bUseEvaluatorInstances)
		{
			UE_LOG(LogDamageBehaviorsSystem, Warning, TEXT("%s: a source in %s has neither SourceTag nor LegacySourceName, ignored"), *GetPathNameSafe(this), DeclaredIn);
		}
	};
	for (const FDBSSourceDef& Def : AdditionalSources)
	{
		AddDeclaredSource(Def, TEXT("AdditionalSources"));
	}
	if (SourcesPreset)
	{
		for (const FDBSSourceDef& Def : SourcesPreset->Sources)
		{
			AddDeclaredSource(Def, *GetNameSafe(SourcesPreset));
		}
	}

	if (bUseLegacyGlobalEvaluators)
	{
		auto AddEvaluator = [&](UDamageBehaviorsSourceEvaluator* Evaluator)
		{
			FDamageBehaviorsSource Source(Evaluator->SourceName, SourceOwner, bUseEvaluatorInstances ? Evaluator : nullptr);
			Source.SourceTag = Evaluator->SourceTag;
			if (!Source.SourceTag.IsValid() && !Source.SourceName.IsEmpty())
			{
				// Project tags can alias existing evaluators without changing their Blueprint defaults.
				Source.SourceTag = FGameplayTag::RequestGameplayTag(FName(*FString::Printf(TEXT("DamageBehaviors.Source.%s"), *Source.SourceName)), false);
			}
			AddSource(MoveTemp(Source), TEXT("DamageBehaviorsSourcesEvaluators"));
		};
		if (bUseEvaluatorInstances)
		{
			for (UDamageBehaviorsSourceEvaluator* Evaluator : DamageBehaviorsSourceEvaluators) AddEvaluator(Evaluator);
		}
		else
		{
			for (const TSubclassOf<UDamageBehaviorsSourceEvaluator>& Class : GetDefault<UDamageBehaviorsSystemSettings>()->DamageBehaviorsSourcesEvaluators)
			{
				if (Class) AddEvaluator(Class.GetDefaultObject());
			}
		}
	}
	return Sources;
}

TArray<FDBSHitRegistratorsSource> UDamageBehaviorsComponent::BuildHitRegistratorsSources() const
{
	TArray<FDBSHitRegistratorsSource> Result = {};

	// ThisActor capsules come from the component owner, as before sources were declarable
	FDBSHitRegistratorsSource OwnerCapsulesSource = {};
	OwnerCapsulesSource.SourceName = DEFAULT_DAMAGE_BEHAVIOR_SOURCE;
	OwnerCapsulesSource.SourceTag = DBSGameplayTags::TAG_DamageBehaviors_Source_ThisActor;
	OwnerCapsulesSource.Actor = GetOwner();
	FindCapsuleHitRegistrators(OwnerCapsulesSource.Actor).GenerateValueArray(OwnerCapsulesSource.CapsuleHitRegistrators);
	Result.Add(OwnerCapsulesSource);

	for (const FDamageBehaviorsSource& Source : DamageBehaviorsSources)
	{
		// already collected from the owner above
		if (Source.MatchesName(DEFAULT_DAMAGE_BEHAVIOR_SOURCE) || Source.MatchesTag(DBSGameplayTags::TAG_DamageBehaviors_Source_ThisActor))
		{
			continue;
		}

		AActor* SourceActor = Source.GetSourceActor();
		if (!IsValid(SourceActor))
		{
			continue;
		}

		FDBSHitRegistratorsSource CapsulesSource = {};
		CapsulesSource.SourceName = Source.SourceName;
		CapsulesSource.SourceTag = Source.SourceTag;
		CapsulesSource.Actor = SourceActor;
		FindCapsuleHitRegistrators(SourceActor).GenerateValueArray(CapsulesSource.CapsuleHitRegistrators);
		Result.Add(CapsulesSource);
	}

	return Result;
}

TMap<FString, UCapsuleHitRegistrator*> UDamageBehaviorsComponent::FindCapsuleHitRegistrators(AActor* Actor) const
{
	TMap<FString, UCapsuleHitRegistrator*> Result;

	TArray<UActorComponent*> CapsuleHitRegistratorsActorComponents;
	Actor->GetComponents(UCapsuleHitRegistrator::StaticClass(), CapsuleHitRegistratorsActorComponents, true);

	for (UActorComponent* ActorComponent : CapsuleHitRegistratorsActorComponents)
	{
		UCapsuleHitRegistrator* CapsuleHitRegistrator = StaticCast<UCapsuleHitRegistrator*>(ActorComponent);
		Result.Add(CapsuleHitRegistrator->GetName(), CapsuleHitRegistrator);
	}

	return Result;
}

void UDamageBehaviorsComponent::PostLoad()
{
	Super::PostLoad();
	SyncAllBehaviorSources();
}

void UDamageBehaviorsComponent::SyncAllBehaviorSources()
{
	for (UDamageBehavior* Behavior : DamageBehaviorsList)
	{
		if (Behavior)
		{
			Behavior->SyncSourcesFromSettings();
		}
	}
}

void UDamageBehaviorsComponent::DefaultOnHitAnything(
	const FDBSHitRegistratorHitResult& HitRegistratorHitResult,
	const class UDamageBehavior* DamageBehavior,
	const UCapsuleHitRegistrator* CapsuleHitRegistrator,
	const FInstancedStruct& Payload)
{
	if (OnHitAnything.IsBound())
	{
		TArray<FGameplayTag> BehaviorTags;
		DamageBehavior->Tags.GetGameplayTagArray(BehaviorTags);
		const FString DamageBehaviorName = !DamageBehavior->Description.IsEmpty()
			? DamageBehavior->Description
			: (BehaviorTags.Num() > 0 ? BehaviorTags[0].ToString() : FString());
		OnHitAnything.Broadcast(DamageBehavior, DamageBehaviorName, HitRegistratorHitResult, CapsuleHitRegistrator, Payload);
	}
}
