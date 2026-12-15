#include "CollisionTestObserver.h"
#include "ANS_InvokeDamageBehavior.h"
#include "Serialization/ObjectReader.h"
#include "Serialization/ObjectWriter.h"
#include "UObject/UnrealType.h"
#include "DamageBehavior.h"
#include "Components/SphereComponent.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/Actor.h"
#include "GameFramework/WorldSettings.h"
#include "Misc/AutomationTest.h"
#include "GameplayTagsManager.h"
#include "UObject/StrongObjectPtr.h"

#if WITH_EDITOR && WITH_DEV_AUTOMATION_TESTS

namespace DBSHitRegistratorTagsTests
{
	class FFixture
	{
	public:
		FFixture()
		{
			if (!GEngine) return;
			static uint32 Counter = 0;
			const FString Name = FString::Printf(TEXT("DBSTagWorld_%u"), Counter++);
			World = UWorld::CreateWorld(EWorldType::Game, false, *Name, GetTransientPackage());
			if (!World) return;
			GEngine->CreateNewWorldContext(EWorldType::Game).SetCurrentWorld(World);
			World->InitializeActorsForPlay(FURL());
			if (IsValid(World->GetWorldSettings())) World->GetWorldSettings()->NotifyBeginPlay();
			World->BeginPlay();
			Owner = World->SpawnActor<AActor>();
			Registrator = NewObject<UCapsuleHitRegistrator>(Owner);
			Owner->SetRootComponent(Registrator);
			Registrator->SetCapsuleSize(10.0f, 20.0f);
			Registrator->RegisterComponent();
			Behavior.Reset(NewObject<UDamageBehavior>(Owner));
			Behavior->HitDetectionSettings.bUseCustomTraceChannel = true;
			Behavior->HitDetectionSettings.CustomTraceChannel = ECC_Visibility;
			Observer.Reset(NewObject<UDBSCollisionTestObserver>());
			Registrator->OnHitRegistered.AddDynamic(Observer.Get(), &UDBSCollisionTestObserver::OnHit);
		}

		~FFixture()
		{
			if (Behavior.Get()) Behavior->MakeActive(false, FInstancedStruct());
			if (World && GEngine)
			{
				World->EndPlay(EEndPlayReason::Quit);
				for (TActorIterator<AActor> It(World); It; ++It) It->Destroy();
				GEngine->DestroyWorldContext(World);
				World->DestroyWorld(false);
			}
		}

		AActor* SpawnTarget()
		{
			AActor* Target = World->SpawnActor<AActor>();
			USphereComponent* Sphere = NewObject<USphereComponent>(Target);
			Target->SetRootComponent(Sphere);
			Sphere->InitSphereRadius(15.0f);
			Sphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
			Sphere->SetCollisionObjectType(ECC_WorldDynamic);
			Sphere->SetCollisionResponseToAllChannels(ECR_Overlap);
			Sphere->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
			Sphere->SetWorldLocation(FVector(100, 0, 0));
			Sphere->RegisterComponent();
			return Target;
		}

		void Init(const FString& SourceName = DEFAULT_DAMAGE_BEHAVIOR_SOURCE)
		{
			FDBSHitRegistratorsSource Source;
			Source.SourceName = SourceName;
			Source.Actor = Owner;
			Source.CapsuleHitRegistrators.Add(Registrator);
			Behavior->Init(Owner, { Source });
		}

		UWorld* World = nullptr;
		AActor* Owner = nullptr;
		UCapsuleHitRegistrator* Registrator = nullptr;
		TStrongObjectPtr<UDamageBehavior> Behavior;
		TStrongObjectPtr<UDBSCollisionTestObserver> Observer;
	};
}

BEGIN_DEFINE_SPEC(FDBSHitRegistratorTagsSpec, "DamageBehaviorsSystem.Collision.HitRegistratorTags",
	EAutomationTestFlags::ProductFilter | EAutomationTestFlags_ApplicationContextMask)
END_DEFINE_SPEC(FDBSHitRegistratorTagsSpec)

void FDBSHitRegistratorTagsSpec::Define()
{
	static const FGameplayTag TAG_DBSTestHitBoxBlade = UGameplayTagsManager::Get().AddNativeGameplayTag(FName(TEXT("DamageBehaviors.HitBox.TestBlade")));
	static const FGameplayTag TAG_DBSTestHitBoxBladeTip = UGameplayTagsManager::Get().AddNativeGameplayTag(FName(TEXT("DamageBehaviors.HitBox.TestBlade.Tip")));
	static const FGameplayTag TAG_DBSTestHitBoxOther = UGameplayTagsManager::Get().AddNativeGameplayTag(FName(TEXT("DamageBehaviors.HitBox.TestOther")));
	It("uses the same exact tag selection for activation and real trace ticks", [this]()
	{
		struct FCase
		{
			const TCHAR* Name;
			FGameplayTag RegistratorTag;
			FGameplayTag SelectionTag;
			bool bNameMatches;
			bool bExpected;
		};
		const FCase Cases[] = {
			{ TEXT("legacy name match"), TAG_DBSTestHitBoxOther, FGameplayTag(), true, true },
			{ TEXT("legacy name mismatch"), TAG_DBSTestHitBoxBlade, FGameplayTag(), false, false },
			{ TEXT("empty selection and registrator"), FGameplayTag(), FGameplayTag(), false, false },
			{ TEXT("tag only"), TAG_DBSTestHitBoxBlade, TAG_DBSTestHitBoxBlade, false, true },
			{ TEXT("tag and name both match"), TAG_DBSTestHitBoxBlade, TAG_DBSTestHitBoxBlade, true, true },
			{ TEXT("wrong tag overrides matching name"), TAG_DBSTestHitBoxOther, TAG_DBSTestHitBoxBlade, true, false },
			{ TEXT("empty registrator tags override matching name"), FGameplayTag(), TAG_DBSTestHitBoxBlade, true, false },
			{ TEXT("parent selection does not match child"), TAG_DBSTestHitBoxBladeTip, TAG_DBSTestHitBoxBlade, true, false },
			{ TEXT("child selection does not match parent"), TAG_DBSTestHitBoxBlade, TAG_DBSTestHitBoxBladeTip, true, false },
		};

		for (const FCase& Case : Cases)
		{
			DBSHitRegistratorTagsTests::FFixture F;
			if (!TestNotNull(TEXT("world"), F.World)) return;
			if (Case.RegistratorTag.IsValid()) F.Registrator->Tags.AddTag(Case.RegistratorTag);
			FDBSHitRegistratorsToActivateSource Selection;
			Selection.SourceName = DEFAULT_DAMAGE_BEHAVIOR_SOURCE;
			if (Case.SelectionTag.IsValid()) Selection.HitRegistratorTags.AddTag(Case.SelectionTag);
			if (Case.bNameMatches) Selection.HitRegistratorsNames.Add(F.Registrator->GetName());
			else if (FCString::Strcmp(Case.Name, TEXT("tag only")) != 0 && FCString::Strcmp(Case.Name, TEXT("empty selection and registrator")) != 0)
			{
				Selection.HitRegistratorsNames.Add(TEXT("WrongName"));
			}
			F.Behavior->HitRegistratorsToActivateBySource = { Selection };
			F.Init();
			AActor* Target = F.SpawnTarget();
			F.Behavior->MakeActive(true, FInstancedStruct());
			TestEqual(FString::Printf(TEXT("%s: activation"), Case.Name), F.Registrator->IsHitRegistrationEnabled(), Case.bExpected);

			// Force enabled even for rejected capsules, so Tick's filtering is tested independently.
			F.Registrator->SetIsHitRegistrationEnabled(true, F.Behavior->HitDetectionSettings);
			F.Registrator->SetWorldLocation(FVector(200, 0, 0));
			F.Behavior->Tick(0.016f);
			TestEqual(FString::Printf(TEXT("%s: real tick hit"), Case.Name), F.Observer->Contains(Target), Case.bExpected);
			F.Registrator->SetIsHitRegistrationEnabled(false, F.Behavior->HitDetectionSettings);
		}
	});

	It("prefers a tagged source row over an earlier legacy name row", [this]()
	{
		DBSHitRegistratorTagsTests::FFixture F;
		if (!TestNotNull(TEXT("world"), F.World)) return;
		const FGameplayTag SourceTag = UGameplayTagsManager::Get().AddNativeGameplayTag(FName(TEXT("DamageBehaviors.Source.TestHand")));
		F.Registrator->Tags.AddTag(TAG_DBSTestHitBoxBlade);
		FDBSHitRegistratorsToActivateSource Legacy;
		Legacy.SourceName = TEXT("Hand");
		Legacy.HitRegistratorTags.AddTag(TAG_DBSTestHitBoxOther);
		FDBSHitRegistratorsToActivateSource Tagged;
		Tagged.SourceTag = SourceTag;
		Tagged.HitRegistratorTags.AddTag(TAG_DBSTestHitBoxBlade);
		F.Behavior->HitRegistratorsToActivateBySource = { Legacy, Tagged };
		FDBSHitRegistratorsSource Source;
		Source.SourceName = TEXT("Hand");
		Source.SourceTag = SourceTag;
		Source.Actor = F.Owner;
		Source.CapsuleHitRegistrators.Add(F.Registrator);
		F.Behavior->Init(F.Owner, { Source });
		AActor* Target = F.SpawnTarget();
		F.Behavior->MakeActive(true, FInstancedStruct());
		TestTrue(TEXT("tagged row enables the capsule"), F.Registrator->IsHitRegistrationEnabled());
		F.Registrator->SetWorldLocation(FVector(200, 0, 0));
		F.Behavior->Tick(0.016f);
		TestTrue(TEXT("tagged row controls trace tick"), F.Observer->Contains(Target));
		F.Behavior->MakeActive(false, FInstancedStruct());
		TestFalse(TEXT("tagged row disables the capsule"), F.Registrator->IsHitRegistrationEnabled());
	});

	It("selects each source independently and ignores unconfigured sources", [this]()
	{
		DBSHitRegistratorTagsTests::FFixture F;
		if (!TestNotNull(TEXT("world"), F.World)) return;
		AActor* OtherActor = F.World->SpawnActor<AActor>();
		UCapsuleHitRegistrator* Other = NewObject<UCapsuleHitRegistrator>(OtherActor);
		OtherActor->SetRootComponent(Other);
		Other->RegisterComponent();
		AActor* MissingActor = F.World->SpawnActor<AActor>();
		UCapsuleHitRegistrator* Missing = NewObject<UCapsuleHitRegistrator>(MissingActor);
		MissingActor->SetRootComponent(Missing);
		Missing->RegisterComponent();
		F.Registrator->Tags.AddTag(TAG_DBSTestHitBoxBlade);
		Other->Tags.AddTag(TAG_DBSTestHitBoxBlade);
		Missing->Tags.AddTag(TAG_DBSTestHitBoxBlade);

		FDBSHitRegistratorsToActivateSource First;
		First.SourceName = DEFAULT_DAMAGE_BEHAVIOR_SOURCE;
		First.HitRegistratorTags.AddTag(TAG_DBSTestHitBoxBlade);
		FDBSHitRegistratorsToActivateSource Second;
		Second.SourceName = TEXT("OtherSource");
		Second.HitRegistratorTags.AddTag(TAG_DBSTestHitBoxOther);
		Second.HitRegistratorsNames.Add(Other->GetName());
		F.Behavior->HitRegistratorsToActivateBySource = { First, Second };
		FDBSHitRegistratorsSource A;
		A.SourceName = First.SourceName;
		A.Actor = F.Owner;
		A.CapsuleHitRegistrators.Add(F.Registrator);
		FDBSHitRegistratorsSource B;
		B.SourceName = Second.SourceName;
		B.Actor = OtherActor;
		B.CapsuleHitRegistrators.Add(Other);
		FDBSHitRegistratorsSource C;
		C.SourceName = TEXT("UnconfiguredSource");
		C.Actor = MissingActor;
		C.CapsuleHitRegistrators.Add(Missing);
		F.Behavior->Init(F.Owner, { A, B, C });
		F.Behavior->MakeActive(true, FInstancedStruct());
		TestTrue(TEXT("first source matches tags"), F.Registrator->IsHitRegistrationEnabled());
		TestFalse(TEXT("second source rejects despite matching name"), Other->IsHitRegistrationEnabled());
		TestFalse(TEXT("unconfigured source is ignored"), Missing->IsHitRegistrationEnabled());
		F.Behavior->MakeActive(false, FInstancedStruct());
		TestFalse(TEXT("matched registrator is disabled"), F.Registrator->IsHitRegistrationEnabled());
	});

	It("retains legacy identifiers through serialization and exposes them as disabled", [this]()
	{
		const FProperty* DescriptionProperty = FindFProperty<FProperty>(UDamageBehavior::StaticClass(), TEXT("Description"));
		const FProperty* NameProperty = FindFProperty<FProperty>(UANS_InvokeDamageBehavior::StaticClass(), TEXT("Name"));
		if (!TestNotNull(TEXT("Description property"), DescriptionProperty) || !TestNotNull(TEXT("Name property"), NameProperty)) return;
		TestFalse(TEXT("description is not Blueprint read-only"), DescriptionProperty->HasAnyPropertyFlags(CPF_BlueprintReadOnly));
		TestTrue(TEXT("description has disabled editor condition"), DescriptionProperty->GetMetaData(TEXT("EditCondition")) == TEXT("false"));
		TestTrue(TEXT("notify state class is const"), UANS_InvokeDamageBehavior::StaticClass()->HasAnyClassFlags(CLASS_Const));
		TestTrue(TEXT("name inherits Blueprint read-only from const class"), NameProperty->HasAnyPropertyFlags(CPF_BlueprintReadOnly));
		TestTrue(TEXT("name has disabled editor condition"), NameProperty->GetMetaData(TEXT("EditCondition")) == TEXT("false"));

		TStrongObjectPtr<UDamageBehavior> OriginalBehavior(NewObject<UDamageBehavior>());
		OriginalBehavior->Description = TEXT("LegacyAttack");
		FDBSHitRegistratorsToActivateSource Selection(DEFAULT_DAMAGE_BEHAVIOR_SOURCE, { TEXT("LegacyCapsule") });
		OriginalBehavior->HitRegistratorsToActivateBySource = { Selection };
		TArray<uint8> BehaviorBytes;
		FObjectWriter BehaviorWriter(OriginalBehavior.Get(), BehaviorBytes, false, false, false);
		TStrongObjectPtr<UDamageBehavior> RestoredBehavior(NewObject<UDamageBehavior>());
		FObjectReader BehaviorReader(RestoredBehavior.Get(), BehaviorBytes);
		TestEqual(TEXT("description survives roundtrip"), RestoredBehavior->Description, FString(TEXT("LegacyAttack")));
		TestTrue(TEXT("registrator name survives roundtrip"), RestoredBehavior->HitRegistratorsToActivateBySource.ContainsByPredicate([](const FDBSHitRegistratorsToActivateSource& Source) { return Source.HitRegistratorsNames.Contains(TEXT("LegacyCapsule")); }));

		TStrongObjectPtr<UANS_InvokeDamageBehavior> OriginalNotify(NewObject<UANS_InvokeDamageBehavior>());
		OriginalNotify->Name = TEXT("LegacyNotify");
		TArray<uint8> NotifyBytes;
		FObjectWriter NotifyWriter(OriginalNotify.Get(), NotifyBytes, false, false, false);
		TStrongObjectPtr<UANS_InvokeDamageBehavior> RestoredNotify(NewObject<UANS_InvokeDamageBehavior>());
		FObjectReader NotifyReader(RestoredNotify.Get(), NotifyBytes);
		TestEqual(TEXT("notify name survives roundtrip"), RestoredNotify->Name, FString(TEXT("LegacyNotify")));
	});

	It("preserves ThisActor names and tags across repeated settings sync", [this]()
	{
		TStrongObjectPtr<UDamageBehavior> Behavior(NewObject<UDamageBehavior>());
		FDBSHitRegistratorsToActivateSource Selection;
		Selection.SourceName = DEFAULT_DAMAGE_BEHAVIOR_SOURCE;
		Selection.HitRegistratorsNames = { TEXT("LegacyBlade") };
		Selection.HitRegistratorTags.AddTag(TAG_DBSTestHitBoxBlade);
		Selection.HitRegistratorTags.AddTag(TAG_DBSTestHitBoxOther);
		Behavior->HitRegistratorsToActivateBySource = { Selection };
		for (int32 Iteration = 0; Iteration < 2; ++Iteration)
		{
			Behavior->SyncSourcesFromSettings();
			const FDBSHitRegistratorsToActivateSource* Found = Behavior->HitRegistratorsToActivateBySource.FindByPredicate(
				[](const FDBSHitRegistratorsToActivateSource& Source) { return Source.SourceName == DEFAULT_DAMAGE_BEHAVIOR_SOURCE; });
			if (!TestNotNull(TEXT("ThisActor source survives sync"), Found)) return;
			TestEqual(TEXT("legacy name count"), Found->HitRegistratorsNames.Num(), 1);
			TestTrue(TEXT("legacy name preserved"), Found->HitRegistratorsNames.Contains(TEXT("LegacyBlade")));
			TestEqual(TEXT("tag count"), Found->HitRegistratorTags.Num(), 2);
			TestTrue(TEXT("first tag preserved"), Found->HitRegistratorTags.HasTagExact(TAG_DBSTestHitBoxBlade));
			TestTrue(TEXT("second tag preserved"), Found->HitRegistratorTags.HasTagExact(TAG_DBSTestHitBoxOther));
		}
	});
}

#endif
