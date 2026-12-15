// Fill out your copyright notice in the Description page of Project Settings.


#include "DamageBehavior.h"

#include "Kismet/GameplayStatics.h"
#include "CapsuleHitRegistrator.h"
#include "DBSGameplayTags.h"
#include "DamageBehaviorsSystemSettings.h"
#include "Engine/SCS_Node.h"
#include "Engine/SimpleConstructionScript.h"
#include "Misc/EngineVersionComparison.h"
#include "Perception/AISense_Hearing.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(DamageBehavior)

namespace
{
	const FDBSHitRegistratorsToActivateSource* FindSourceSelection(
		const TArray<FDBSHitRegistratorsToActivateSource>& Selections, const FDBSHitRegistratorsSource& Source)
	{
		if (Source.SourceTag.IsValid())
		{
			if (const FDBSHitRegistratorsToActivateSource* Tagged = Selections.FindByPredicate([&](const FDBSHitRegistratorsToActivateSource& Selection)
			{
				return Selection.SourceTag.IsValid() && Selection.SourceTag.MatchesTagExact(Source.SourceTag);
			})) return Tagged;
		}
		return Selections.FindByPredicate([&](const FDBSHitRegistratorsToActivateSource& Selection) { return Selection.MatchesSource(Source); });
	}

	bool MatchesRegistrator(const FDBSHitRegistratorsToActivateSource& Selection, const UCapsuleHitRegistrator* Registrator)
	{
		return !Selection.HitRegistratorTags.IsEmpty()
			? Registrator->Tags.HasAnyExact(Selection.HitRegistratorTags)
			: Selection.HitRegistratorsNames.Contains(Registrator->GetName());
	}
}

// Registering for tick from the constructor ensures IsInGameThread(), and DamageBehaviors are Instanced
// subobjects that the async loading thread constructs while streaming their owning actor in.
// So we start as Never and turn ticking on in Init(), which always runs on the game thread.
// The ETickableTickType constructor overload only exists from 5.8; on 5.6 the default constructor
// queues the object and GetTickableTickType() is queried on the game thread later, which is equivalent.
UDamageBehavior::UDamageBehavior()
#if !UE_VERSION_OLDER_THAN(5, 8, 0)
	: FTickableGameObject(ETickableTickType::Never)
#endif
{
	// by default FTickableGameObject use TG_PostPhysics
	// SetTickGroup(TG_PostPhysics);
}

void UDamageBehavior::BeginDestroy()
{
	// FTickableGameObject requirement for UObjects: never tick past the start of destruction,
	// see the comment in Tickable.h. Closes the same teardown window as the IsTickable gate.
	SetTickableTickType(ETickableTickType::Never);
	Super::BeginDestroy();
}

void UDamageBehavior::Init(
	AActor* Owner_In,
	const TArray<FDBSHitRegistratorsSource>& CapsuleHitRegistratorsSources_In
)
{
	ApplyLegacyMigration();

	// Deferred from the constructor, see the comment there. Conditional keeps the old behaviour:
	// registered every frame but only ticked while IsTickable() is true.
	SetTickableTickType(ETickableTickType::Conditional);

    OwnerActor = Owner_In;
	HitRegistratorsSources = CapsuleHitRegistratorsSources_In;

	BindHitRegistrators();
}

void UDamageBehavior::BindHitRegistrators()
{
	for (const FDBSHitRegistratorsSource& CapsuleHitRegistratorsSource : HitRegistratorsSources)
	{
		if (IsValid(CapsuleHitRegistratorsSource.Actor) && CapsuleHitRegistratorsSource.CapsuleHitRegistrators.Num() > 0)
		{
			for (UCapsuleHitRegistrator* CapsuleHitRegistrator : CapsuleHitRegistratorsSource.CapsuleHitRegistrators)
			{
				if (!IsValid(CapsuleHitRegistrator)) continue;
				// TODO check that "AddUniqueDynamic" correctly works
				CapsuleHitRegistrator->OnHitRegistered.AddUniqueDynamic(this, &UDamageBehavior::HandleHitInternally);
			}
		}
		else
		{
			// TODO: validation failed message
		}
	}
}

bool UDamageBehavior::RefreshHitRegistratorsSources(const TArray<FDBSHitRegistratorsSource>& CapsuleHitRegistratorsSources_In)
{
	// An open window must be closed on exactly the capsules it enabled, so the set is only swapped between windows.
	if (bIsActive)
	{
		return false;
	}

	TSet<const UCapsuleHitRegistrator*> NewCapsules;
	for (const FDBSHitRegistratorsSource& Source : CapsuleHitRegistratorsSources_In)
	{
		for (const UCapsuleHitRegistrator* Capsule : Source.CapsuleHitRegistrators)
		{
			NewCapsules.Add(Capsule);
		}
	}
	// stop listening to capsules that left (e.g. the weapon was unequipped)
	for (const FDBSHitRegistratorsSource& Source : HitRegistratorsSources)
	{
		for (UCapsuleHitRegistrator* Capsule : Source.CapsuleHitRegistrators)
		{
			if (IsValid(Capsule) && !NewCapsules.Contains(Capsule))
			{
				Capsule->OnHitRegistered.RemoveDynamic(this, &UDamageBehavior::HandleHitInternally);
			}
		}
	}

	HitRegistratorsSources = CapsuleHitRegistratorsSources_In;
	BindHitRegistrators();
	return true;
}

AActor* UDamageBehavior::GetHitTarget_Implementation(
	AActor* HitActor_In,
	const FDBSHitRegistratorHitResult& HitRegistratorHitResult,
	UCapsuleHitRegistrator* CapsuleHitRegistrator) const
{
	return GetRootAttachedActor(HitActor_In);
}

AActor* UDamageBehavior::GetInstigator_Implementation() const
{
	return GetOwningActor();
}

bool UDamageBehavior::CanMakeValidationTrace_Implementation(
	const FDBSHitRegistratorHitResult& HitRegistratorHitResult,
	UCapsuleHitRegistrator* CapsuleHitRegistrator)
{
	return bMakeValidationTrace;
}

bool UDamageBehavior::MakeValidationTrace_Implementation(
	const FDBSHitRegistratorHitResult& HitRegistratorHitResult,
	UCapsuleHitRegistrator* CapsuleHitRegistrator)
{
	if (!CanMakeValidationTrace(HitRegistratorHitResult, CapsuleHitRegistrator))
	{
		return false;
	}
	
	if (IsValid(GetOwningActor()))
	{
		AActor* OwnerCharacter = GetOwningActor()->GetOwner();
		if (IsValid(OwnerCharacter))
		{
			FHitResult OutHit;
			FVector StartLocation = GetOwningActor()->GetRootComponent()->GetComponentLocation();
			FVector EndLocation = StartLocation + (CapsuleHitRegistrator->GetUpVector() * CapsuleHitRegistrator->GetUnscaledCapsuleHalfHeight() * 2.f);
			ETraceTypeQuery Channel = UEngineTypes::ConvertToTraceType(CapsuleHitRegistrator->GetTraceChannel()); 
			TArray<AActor*> Actors;
			Actors.Add(OwnerCharacter);
			UKismetSystemLibrary::LineTraceSingle(GetWorld(), StartLocation, EndLocation, Channel, false, Actors, EDrawDebugTrace::None,
				OutHit,true, FLinearColor::Yellow, FLinearColor::Blue, 10.f);
			if (OutHit.bBlockingHit)
			{
				return false;
			}
			else
			{
				return true;
			}
		}
		return true;
	}
	return true;
}

TArray<UCapsuleHitRegistrator*> UDamageBehavior::GetCapsuleHitRegistratorsFromAllSources() const
{
	TArray<UCapsuleHitRegistrator*> Result = {};
	for (FDBSHitRegistratorsSource CapsuleHitRegistratorsSource : HitRegistratorsSources)
	{
		Result.Append(CapsuleHitRegistratorsSource.CapsuleHitRegistrators);
	}
	return Result;
}

#if WITH_EDITOR
void UDamageBehavior::PostInitProperties()
{
	Super::PostInitProperties();
	ApplyLegacyMigration();
	// Only sync on *instances*, not the CDO
	if (!HasAnyFlags(RF_ClassDefaultObject))
	{
		SyncSourcesFromSettings();
	}
}

void UDamageBehavior::PostLoad()
{
	Super::PostLoad();
	ApplyLegacyMigration();
	SyncSourcesFromSettings();
}

void UDamageBehavior::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
	Super::PostEditChangeProperty(PropertyChangedEvent);
	ApplyLegacyMigration();
	SyncSourcesFromSettings();
}
#endif

void UDamageBehavior::ApplyLegacyMigration()
{
	if (!Tags.HasTagExact(DBSGameplayTags::TAG_DamageBehaviors_Default) && Description == TEXT("DmgBehDefault"))
	{
		Tags.AddTag(DBSGameplayTags::TAG_DamageBehaviors_Default);
	}
}

void UDamageBehavior::SyncSourcesFromSettings()
{
	const UDamageBehaviorsSystemSettings* Settings = GetDefault<UDamageBehaviorsSystemSettings>();
    if (!Settings) return;

    // 1) Build the list of sources known from settings: ThisActor + legacy global evaluators
    struct FDesiredSource
    {
        FString Name;
        FGameplayTag Tag;
    };
    TArray<FDesiredSource> DesiredSources = { { DEFAULT_DAMAGE_BEHAVIOR_SOURCE, DBSGameplayTags::TAG_DamageBehaviors_Source_ThisActor } };
    for (auto& EvalClass : Settings->DamageBehaviorsSourcesEvaluators)
    {
        if (EvalClass)
        {
            if (auto* CDO = EvalClass->GetDefaultObject<UDamageBehaviorsSourceEvaluator>())
            {
                const bool bAlreadyListed = DesiredSources.ContainsByPredicate([&](const FDesiredSource& D) { return D.Name == CDO->SourceName; });
                if (!CDO->SourceName.IsEmpty() && !bAlreadyListed)
                {
                    DesiredSources.Add({ CDO->SourceName, CDO->SourceTag });
                }
            }
        }
    }

    // 2) Settings sources first (existing row reused, otherwise a fresh empty row), then every other existing
    //    row untouched. Nothing is ever dropped: rows for sources that are not in settings (component/preset
    //    sources, tag-only rows, sources removed from settings) keep their data.
    const TArray<FDBSHitRegistratorsToActivateSource>& OldSources = HitRegistratorsToActivateBySource;
    TArray<FDBSHitRegistratorsToActivateSource> NewSources;
    TArray<bool> bUsed;
    bUsed.Init(false, OldSources.Num());

    for (const FDesiredSource& Desired : DesiredSources)
    {
        const int32 FoundIdx = OldSources.IndexOfByPredicate([&](const FDBSHitRegistratorsToActivateSource& E)
        {
            const int32 Idx = UE_PTRDIFF_TO_INT32(&E - OldSources.GetData());
            if (bUsed[Idx]) return false;
            return (!E.SourceName.IsEmpty() && E.SourceName == Desired.Name)
                || (E.SourceTag.IsValid() && Desired.Tag.IsValid() && E.SourceTag.MatchesTagExact(Desired.Tag));
        });

        if (FoundIdx != INDEX_NONE)
        {
            NewSources.Add(OldSources[FoundIdx]);
            bUsed[FoundIdx] = true;
        }
        else
        {
            FDBSHitRegistratorsToActivateSource E;
            E.SourceName = Desired.Name;
            NewSources.Add(E);
        }
    }
    for (int32 i = 0; i < OldSources.Num(); ++i)
    {
        if (!bUsed[i])
        {
            NewSources.Add(OldSources[i]);
        }
    }

    // 3) Changed only if a row was added or the order differs - rows are copied, never altered
    bool bChanged = NewSources.Num() != OldSources.Num();
    for (int32 i = 0; !bChanged && i < NewSources.Num(); ++i)
    {
        bChanged = NewSources[i].SourceName != OldSources[i].SourceName
            || NewSources[i].SourceTag != OldSources[i].SourceTag;
    }

    if (bChanged)
    {
        Modify();
        HitRegistratorsToActivateBySource = MoveTemp(NewSources);
    }
}

TArray<FString> UDamageBehavior::GetHitRegistratorsNameOptions() const
{
	TArray<FString> Result = {};
	UObject* Outer = GetOuter();
	Result = GetNamesOfComponentsOnObject(Outer, UCapsuleHitRegistrator::StaticClass());
	return Result;
}

void UDamageBehavior::HandleHitInternally(const FDBSHitRegistratorHitResult& HitRegistratorHitResult, UCapsuleHitRegistrator* CapsuleHitRegistrator)
{
    if (!bIsActive) return;

	if (bMakeValidationTrace)
	{
		if (!MakeValidationTrace(HitRegistratorHitResult, CapsuleHitRegistrator))
		{
			return;
		}
	}

    AActor* HitActor = HitRegistratorHitResult.HitActor.Get();
    if (!IsValid(HitActor) || this->HitActors.Contains(HitActor)) return;

	auto CVarDBSHitLog = IConsoleManager::Get().FindConsoleVariable(TEXT("DamageBehaviorsSystem.HitLog"));
	bool bIsDebugEnabled = CVarDBSHitLog ? CVarDBSHitLog->GetBool() : false;
	if (bIsDebugEnabled && OwnerActor.IsValid())
	{
		FString HitActorsStr = "";
		for (TWeakObjectPtr<AActor> Actor : this->HitActors)
		{
			if (Actor.IsValid())
			{
				HitActorsStr += Actor.Get()->GetName() + ", ";
			}
		}

		int32 Seconds = 0;
		double Milliseconds = 0;
		UGameplayStatics::GetAccurateRealTime(Seconds, Milliseconds);
		FColor DebugColor = FColor::MakeRandomColor();
		FString SurfaceName = "Surface_Error";
		if (const UEnum* EnumPtr = StaticEnum<EPhysicalSurface>())
		{
			SurfaceName = EnumPtr->GetDisplayNameTextByValue((int64)HitRegistratorHitResult.PhysicalSurfaceType).ToString();
		}
		
		DrawDebugString(
			OwnerActor->GetWorld(),
			HitRegistratorHitResult.HitResult.Location + FVector(0.0f, 25.0f, 0.0f),
			FString::Printf(TEXT("%s try hit %s | Time: %fs | %s | HitActors %s"), *HitRegistratorHitResult.Instigator->GetName(), *HitActor->GetName(), (Seconds + Milliseconds), *SurfaceName, *HitActorsStr),
			nullptr,
			DebugColor,
			1.0f,
			true
		);
		DrawDebugPoint(OwnerActor->GetWorld(), HitRegistratorHitResult.HitResult.Location, 10,
			DebugColor, false, 1, -1);
	}

	AActor* HitTargetActor = HitActor;
    if (CanBeAddedToHittedActors(HitRegistratorHitResult, CapsuleHitRegistrator))
    {
    	// UObject* HitTarget = IHittableInterface::Execute_GetHitTarget(HitActor);
    	HitTargetActor = GetHitTarget(HitActor, HitRegistratorHitResult, CapsuleHitRegistrator);
    	if (IsValid(HitTargetActor) && IsValid(HitActor) && HitTargetActor != HitActor)
    	{
    		// HitTarget - это всегда BaseCharacter, поэтому его можно аттачить к капсуле
    		AddHittedActor(HitTargetActor, true, true);

    		// TODO: remove and test
    		// and current HitActor, mostly it should be attached
    		// but for sure/safety adding explicitly
    		AddHittedActor(HitActor, false, true);
    	}
    	else
    	{
    		// если нету HitTarget'а(BaseCharacter'а) значит можно аттачить к капсуле
    		AddHittedActor(HitActor, true, true);
    	}
    }

	FInstancedStruct Payload_Out = {};
	bool bResult = ProcessHit(HitRegistratorHitResult, CapsuleHitRegistrator, Payload_Out);

	if (bResult)
	{
		if (OnHitRegistered.IsBound())
		{
			OnHitRegistered.Broadcast(HitRegistratorHitResult, this, CapsuleHitRegistrator, Payload_Out);
		}
	}
}

void UDamageBehavior::Tick(float DeltaTime)
{
	if (!bIsActive)
	{
		return;
	}

	if (HitDetectionSettings.HitDetectionType != EDamageBehaviorHitDetectionType::ByTrace)
	{
		return;
	}

	for (const FDBSHitRegistratorsSource& CapsuleHitRegistratorsSource : HitRegistratorsSources)
	{
		const FDBSHitRegistratorsToActivateSource* HitRegistratorsToActivate = FindSourceSelection(HitRegistratorsToActivateBySource, CapsuleHitRegistratorsSource);

		if (!HitRegistratorsToActivate)
		{
			continue;
		}

		for (UCapsuleHitRegistrator* CapsuleHitRegistrator : CapsuleHitRegistratorsSource.CapsuleHitRegistrators)
		{
			if (!IsValid(CapsuleHitRegistrator))
			{
				continue;
			}

			if (CapsuleHitRegistrator->GetHitDetectionType() != EDamageBehaviorHitDetectionType::ByTrace)
			{
				continue;
			}

			if (!MatchesRegistrator(*HitRegistratorsToActivate, CapsuleHitRegistrator))
			{
				continue;
			}

			if (!CapsuleHitRegistrator->IsHitRegistrationEnabled())
			{
				continue;
			}

			CapsuleHitRegistrator->TickHitRegistration(DeltaTime);
		}
	}
}

bool UDamageBehavior::IsTickable() const
{
	// OwnerActor.IsValid() reads the GC flags from the object array, so it is false already when
	// the owner is pending kill / marked unreachable, i.e. before the purge can free the registrators
	// or anything in the owner's attach tree that the trace walk dereferences. Without this gate the
	// tickable keeps ticking during world teardown (SimpleTickObjects does not skip garbage objects)
	// and the recursive GetAttachedActors in ProcessHitRegistration walks freed components
	// (BugSplat group AActorForEachAttachedActors, v0.7.29/v0.8.3).
	return bIsActive
		&& OwnerActor.IsValid()
		&& HitDetectionSettings.HitDetectionType == EDamageBehaviorHitDetectionType::ByTrace;
}

void UDamageBehavior::MakeActive_Implementation(bool bShouldActivate, const FInstancedStruct& Payload)
{
    bIsActive = bShouldActivate;
	CurrentInvokePayload = Payload;

	for (const FDBSHitRegistratorsSource& CapsuleHitRegistratorsSource : HitRegistratorsSources)
	{
		if (IsValid(CapsuleHitRegistratorsSource.Actor) && CapsuleHitRegistratorsSource.CapsuleHitRegistrators.Num() > 0)
		{
			const FDBSHitRegistratorsToActivateSource* HitRegistratorsToActivate = FindSourceSelection(HitRegistratorsToActivateBySource, CapsuleHitRegistratorsSource);
			if (!HitRegistratorsToActivate) continue;

			for (UCapsuleHitRegistrator* CapsuleHitRegistrator : CapsuleHitRegistratorsSource.CapsuleHitRegistrators)
			{
				// the source actor can outlive a capsule (or vice versa) when equipment is destroyed mid-window
				if (IsValid(CapsuleHitRegistrator) && MatchesRegistrator(*HitRegistratorsToActivate, CapsuleHitRegistrator))
				{
					CapsuleHitRegistrator->SetIsHitRegistrationEnabled(bShouldActivate, HitDetectionSettings);
				}
			}	
		}
		else
		{
			// TODO: validation failed message
		}
	}
	
    if (!bShouldActivate)
    {
    	OnInvokeEnd.Broadcast(HitActors.Num()>0);
        ClearHittedActors();
    }
}

bool UDamageBehavior::CanBeAddedToHittedActors_Implementation(
	const FDBSHitRegistratorHitResult& HitRegistratorHitResult,
	UCapsuleHitRegistrator* CapsuleHitRegistrator)
{
	return HitRegistratorHitResult.HitActor.IsValid();
}

bool UDamageBehavior::ProcessHit_Implementation(
	const FDBSHitRegistratorHitResult& HitRegistratorHitResult,
	UCapsuleHitRegistrator* CapsuleHitRegistrator,
	FInstancedStruct& Payload_Out)
{
	
	// Report noise event on hit anything, if bReportNoiseEventOnHit in DamageDescription
	if (bReportNoiseEventOnHit)
	{
		AActor* Instigator = GetInstigator();
		UAISense_Hearing::ReportNoiseEvent(this,
			HitRegistratorHitResult.HitResult.Location,
			NoiseEventOnHitSettings.Loudness,
			Instigator,
			NoiseEventOnHitSettings.MaxRange,
			NoiseEventOnHitSettings.Tag);
	}
	
	return true;
}

void UDamageBehavior::AddHittedActor_Implementation(AActor* Actor_In, bool bCanBeAttached, bool bAddAttachedActorsToActorAlso = true)
{
	if (HitDetectionSettings.HitDetectionType == EDamageBehaviorHitDetectionType::ByEntering) return;

    this->HitActors.Add(Actor_In);

	if (bAddAttachedActorsToActorAlso)
	{
		// add all attached actors also
		TArray<AActor*> AttachedActorsToActor;
		Actor_In->GetAttachedActors(AttachedActorsToActor);
		for (AActor* AttachedActor : AttachedActorsToActor)
		{
			this->HitActors.Add(AttachedActor);
		}	
	}
	
    if (bCanBeAttached && this->bAttachEnemiesToCapsuleWhileActive)
    {
        Actor_In->AttachToActor(OwnerActor.Get(), FAttachmentTransformRules(EAttachmentRule::KeepWorld, EAttachmentRule::KeepWorld, EAttachmentRule::KeepWorld, true), NAME_None);
        this->AttachedActors.Add(Actor_In);
    }
}

void UDamageBehavior::ClearHittedActors_Implementation()
{
    for (TWeakObjectPtr<AActor> HitActor : this->AttachedActors)
    {
    	if (!HitActor.IsValid()) continue;
        HitActor->K2_DetachFromActor(EDetachmentRule::KeepWorld, EDetachmentRule::KeepWorld, EDetachmentRule::KeepWorld);
    }
    this->HitActors.Empty();
    this->AttachedActors.Empty();
}

AActor* UDamageBehavior::GetRootAttachedActor(AActor* Actor_In) const
{
	AActor* Current = Actor_In;
	// Loop until there is no longer an AttachParent
	while (AActor* Parent = Current->GetAttachParentActor())
	{
		Current = Parent;
	}
	return Current;
}

TArray<FString> UDamageBehavior::GetNamesOfComponentsOnObject(UObject* OwnerObject, UClass* Class) const
{
	TArray<FString> Result = {};

	UBlueprintGeneratedClass* BlueprintGeneratedClass =
		OwnerObject->IsA<UBlueprintGeneratedClass>() ? Cast<UBlueprintGeneratedClass>(OwnerObject) : Cast<UBlueprintGeneratedClass>(OwnerObject->GetClass());
	if (!BlueprintGeneratedClass)
		return Result;

	TArray<UObject*> DefaultObjectSubobjects;
	BlueprintGeneratedClass->GetDefaultObjectSubobjects(DefaultObjectSubobjects);

	// Search for ActorComponents created from C++
	for (UObject* DefaultSubObject : DefaultObjectSubobjects)
	{
		if (DefaultSubObject->IsA(Class))
		{
			Result.Add(DefaultSubObject->GetName());
		}
	}

	// Search for ActorComponents created in Blueprint
	for (USCS_Node* Node : BlueprintGeneratedClass->SimpleConstructionScript->GetAllNodes())
	{
		if (Node->ComponentClass->IsChildOf(Class))
		{
			Result.Add(Node->GetVariableName().ToString());
		}
	}

	return Result;
}
