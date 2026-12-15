// Source resolution: effective set, finders, legacy evaluators, interface lookup, name/tag aliasing.
#include "SourceTestObjects.h"
#include "ANS_InvokeDamageBehavior.h"
#include "Components/SkeletalMeshComponent.h"
#include "DamageBehaviorsComponent.h"
#include "DamageBehaviorsSystemBlueprintLibrary.h"
#include "DamageBehaviorsSystemSettings.h"
#include "DBSGameplayTags.h"
#include "DBSSourcesDataAsset.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameplayTagsManager.h"
#include "Misc/AutomationTest.h"

#if WITH_EDITOR && WITH_DEV_AUTOMATION_TESTS

namespace DBSSourceResolutionTests
{
	FGameplayTag HandTag() { return UGameplayTagsManager::Get().AddNativeGameplayTag(FName(TEXT("DamageBehaviors.Source.TestHand"))); }
	FGameplayTag OtherTag() { return UGameplayTagsManager::Get().AddNativeGameplayTag(FName(TEXT("DamageBehaviors.Source.TestOther"))); }

	FDBSSourceDef MakeDef(const FGameplayTag& Tag, const FString& LegacyName, TSubclassOf<UDBSSourceFinder> Finder = UDBSTestSourceFinder::StaticClass())
	{
		FDBSSourceDef Def;
		Def.SourceTag = Tag;
		Def.LegacySourceName = LegacyName;
		Def.FinderClass = Finder;
		return Def;
	}

	class FFixture
	{
	public:
		UWorld* World = nullptr;
		TArray<TSubclassOf<UDamageBehaviorsSourceEvaluator>> SavedEvaluators;

		FFixture()
		{
			SavedEvaluators = GetMutableDefault<UDamageBehaviorsSystemSettings>()->DamageBehaviorsSourcesEvaluators;
			GetMutableDefault<UDamageBehaviorsSystemSettings>()->DamageBehaviorsSourcesEvaluators.Reset();
			UDBSTestSourceFinder::Target.Reset();
			UDBSTestLegacyEvaluator::Target.Reset();
			if (!GEngine) return;
			World = UWorld::CreateWorld(EWorldType::Game, false);
			if (World) GEngine->CreateNewWorldContext(EWorldType::Game).SetCurrentWorld(World);
		}

		~FFixture()
		{
			GetMutableDefault<UDamageBehaviorsSystemSettings>()->DamageBehaviorsSourcesEvaluators = SavedEvaluators;
			UDBSTestSourceFinder::Target.Reset();
			UDBSTestLegacyEvaluator::Target.Reset();
			if (World && GEngine)
			{
				GEngine->DestroyWorldContext(World);
				World->DestroyWorld(false);
			}
		}

		// Unregistered component: nothing calls BeginPlay, the test calls Init() itself.
		UDamageBehaviorsComponent* AddComponent(AActor* Actor = nullptr)
		{
			Actor = Actor ? Actor : World->SpawnActor<AActor>();
			UDamageBehaviorsComponent* Component = NewObject<UDamageBehaviorsComponent>(Actor);
			Actor->AddInstanceComponent(Component);
			Component->bUseLegacyGlobalEvaluators = false;
			return Component;
		}

		static UDamageBehavior* AddDefaultBehavior(UDamageBehaviorsComponent* Component)
		{
			UDamageBehavior* Behavior = NewObject<UDamageBehavior>(Component);
			Behavior->Tags.AddTag(DBSGameplayTags::TAG_DamageBehaviors_Default);
			Component->DamageBehaviorsList.Add(Behavior);
			return Behavior;
		}
	};
}

BEGIN_DEFINE_SPEC(FDBSSourceResolutionSpec, "DamageBehaviorsSystem.Sources.Resolution",
	EAutomationTestFlags::ProductFilter | EAutomationTestFlags_ApplicationContextMask)
	TUniquePtr<DBSSourceResolutionTests::FFixture> F;
END_DEFINE_SPEC(FDBSSourceResolutionSpec)

void FDBSSourceResolutionSpec::Define()
{
	using namespace DBSSourceResolutionTests;
	BeforeEach([this]() { F = MakeUnique<FFixture>(); });
	AfterEach([this]() { F.Reset(); });

	It("has only ThisActor without declared or legacy sources", [this]()
	{
		if (!TestNotNull(TEXT("world"), F->World)) return;
		UDamageBehaviorsComponent* Component = F->AddComponent();
		Component->Init();
		const TArray<FDamageBehaviorsSource>& Sources = Component->GetEffectiveSources();
		if (!TestEqual(TEXT("one source"), Sources.Num(), 1)) return;
		TestEqual(TEXT("legacy name"), Sources[0].SourceName, FString(DEFAULT_DAMAGE_BEHAVIOR_SOURCE));
		TestTrue(TEXT("tag"), Sources[0].SourceTag.MatchesTagExact(DBSGameplayTags::TAG_DamageBehaviors_Source_ThisActor));
	});

	It("merges AdditionalSources and SourcesPreset, AdditionalSources winning on the same identity", [this]()
	{
		if (!TestNotNull(TEXT("world"), F->World)) return;
		UDamageBehaviorsComponent* Component = F->AddComponent();
		UDBSSourcesDataAsset* Preset = NewObject<UDBSSourcesDataAsset>();
		Preset->Sources = { MakeDef(HandTag(), TEXT("PresetHand")), MakeDef(OtherTag(), TEXT("")) };
		Component->SourcesPreset = Preset;
		Component->AdditionalSources = { MakeDef(HandTag(), TEXT("AdditionalHand")) };
		Component->Init();
		const TArray<FDamageBehaviorsSource>& Sources = Component->GetEffectiveSources();
		TestEqual(TEXT("ThisActor + hand + other"), Sources.Num(), 3);
		const FDamageBehaviorsSource* Hand = Sources.FindByPredicate([](const FDamageBehaviorsSource& S) { return S.MatchesTag(HandTag()); });
		if (TestNotNull(TEXT("hand source"), Hand))
		{
			TestEqual(TEXT("AdditionalSources wins"), Hand->SourceName, FString(TEXT("AdditionalHand")));
		}
		TestTrue(TEXT("preset-only source present"), Sources.ContainsByPredicate([](const FDamageBehaviorsSource& S) { return S.MatchesTag(OtherTag()); }));
	});

	It("ignores a redefinition of ThisActor", [this]()
	{
		if (!TestNotNull(TEXT("world"), F->World)) return;
		UDamageBehaviorsComponent* Component = F->AddComponent();
		Component->AdditionalSources = { MakeDef(DBSGameplayTags::TAG_DamageBehaviors_Source_ThisActor, TEXT("")) };
		AddExpectedMessagePlain(TEXT("cannot be redefined"), ELogVerbosity::Warning);
		Component->Init();
		TestEqual(TEXT("still only ThisActor"), Component->GetEffectiveSources().Num(), 1);
	});

	It("keeps legacy global evaluators, shadowed by a declared source with the same legacy name", [this]()
	{
		if (!TestNotNull(TEXT("world"), F->World)) return;
		GetMutableDefault<UDamageBehaviorsSystemSettings>()->DamageBehaviorsSourcesEvaluators = { UDBSTestLegacyEvaluator::StaticClass() };

		UDamageBehaviorsComponent* Legacy = F->AddComponent();
		Legacy->bUseLegacyGlobalEvaluators = true;
		const FGameplayTag Alias = UGameplayTagsManager::Get().AddNativeGameplayTag(FName(TEXT("DamageBehaviors.Source.TestLegacyHand")));
		UDamageBehaviorsComponent* Weapon = F->AddComponent();
		UDamageBehavior* WeaponBehavior = FFixture::AddDefaultBehavior(Weapon);
		UDBSTestLegacyEvaluator::Target = Weapon->GetOwner();
		const int32 Before = DBSSourceTests::CountInstances<UDBSTestLegacyEvaluator>();
		const TArray<FDamageBehaviorsSource> Definitions = Legacy->BuildEffectiveSourceDefinitions();
		TestEqual(TEXT("building editor definitions creates no evaluators"), DBSSourceTests::CountInstances<UDBSTestLegacyEvaluator>(), Before);
		TestTrue(TEXT("editor definition has legacy name and registered alias"), Definitions.ContainsByPredicate([&](const FDamageBehaviorsSource& S)
		{
			return S.MatchesName(TEXT("TestLegacyHand")) && S.MatchesTag(Alias);
		}));
		Legacy->Init();
		Legacy->InvokeDamageBehaviorByTagFromSources(DBSGameplayTags::TAG_DamageBehaviors_Default, true, FGameplayTagContainer(Alias), {});
		TestTrue(TEXT("registered tag reaches unchanged global evaluator"), WeaponBehavior->IsActive());
		Legacy->InvokeDamageBehavior(TEXT("DmgBehDefault"), false, { TEXT("TestLegacyHand") }, {});
		TestFalse(TEXT("old string alias still closes the behavior"), WeaponBehavior->IsActive());
		TestTrue(TEXT("legacy evaluator source present"), Legacy->GetEffectiveSources().ContainsByPredicate([](const FDamageBehaviorsSource& S) { return S.MatchesName(TEXT("TestLegacyHand")); }));

		UDamageBehaviorsComponent* Disabled = F->AddComponent();
		Disabled->Init();
		TestEqual(TEXT("legacy evaluators off"), Disabled->GetEffectiveSources().Num(), 1);

		UDamageBehaviorsComponent* Shadowed = F->AddComponent();
		Shadowed->bUseLegacyGlobalEvaluators = true;
		Shadowed->AdditionalSources = { MakeDef(HandTag(), TEXT("TestLegacyHand")) };
		Shadowed->Init();
		int32 Matching = 0;
		for (const FDamageBehaviorsSource& S : Shadowed->GetEffectiveSources())
		{
			if (S.MatchesName(TEXT("TestLegacyHand")))
			{
				++Matching;
				TestTrue(TEXT("declared source wins"), S.FinderClass == UDBSTestSourceFinder::StaticClass());
			}
		}
		TestEqual(TEXT("one source per identity"), Matching, 1);
	});

	It("resolves finders and legacy evaluator classes on the class default object", [this]()
	{
		if (!TestNotNull(TEXT("world"), F->World)) return;
		AActor* Weapon = F->World->SpawnActor<AActor>();
		UDBSTestSourceFinder::Target = Weapon;
		UDBSTestLegacyEvaluator::Target = Weapon;
		const int32 FindersBefore = DBSSourceTests::CountInstances<UDBSTestSourceFinder>();
		const int32 EvaluatorsBefore = DBSSourceTests::CountInstances<UDBSTestLegacyEvaluator>();

		UDamageBehaviorsComponent* Component = F->AddComponent();
		FDBSSourceDef ViaEvaluator = MakeDef(OtherTag(), TEXT(""), nullptr);
		ViaEvaluator.LegacyEvaluatorClass = UDBSTestLegacyEvaluator::StaticClass();
		Component->AdditionalSources = { MakeDef(HandTag(), TEXT("")), ViaEvaluator };
		Component->Init();
		Component->InvokeDamageBehaviorByTagFromSources(DBSGameplayTags::TAG_DamageBehaviors_Default, true, FGameplayTagContainer::CreateFromArray(TArray<FGameplayTag>{ HandTag(), OtherTag() }), FInstancedStruct());

		for (const FDamageBehaviorsSource& S : Component->GetEffectiveSources())
		{
			if (S.MatchesTag(HandTag()) || S.MatchesTag(OtherTag()))
			{
				TestTrue(TEXT("source actor resolved"), S.GetSourceActor() == Weapon);
			}
		}
		TestEqual(TEXT("no finder instances"), DBSSourceTests::CountInstances<UDBSTestSourceFinder>(), FindersBefore);
		TestEqual(TEXT("no evaluator instances"), DBSSourceTests::CountInstances<UDBSTestLegacyEvaluator>(), EvaluatorsBefore);
	});

	It("reaches a declared source both by its legacy name and by its tag", [this]()
	{
		if (!TestNotNull(TEXT("world"), F->World)) return;
		UDamageBehaviorsComponent* Weapon = F->AddComponent();
		UDamageBehavior* WeaponBehavior = FFixture::AddDefaultBehavior(Weapon);
		UDBSTestSourceFinder::Target = Weapon->GetOwner();

		UDamageBehaviorsComponent* Owner = F->AddComponent();
		Owner->AdditionalSources = { MakeDef(HandTag(), TEXT("TestHand")) };
		Owner->Init();

		Owner->InvokeDamageBehaviorByTag(DBSGameplayTags::TAG_DamageBehaviors_Default, true, { TEXT("TestHand") }, FInstancedStruct());
		TestTrue(TEXT("opened by legacy source name"), WeaponBehavior->IsActive());
		Owner->InvokeDamageBehaviorByTagFromSources(DBSGameplayTags::TAG_DamageBehaviors_Default, false, FGameplayTagContainer(HandTag()), FInstancedStruct());
		TestFalse(TEXT("closed by source tag"), WeaponBehavior->IsActive());

		Owner->InvokeDamageBehaviorByTagFromSources(DBSGameplayTags::TAG_DamageBehaviors_Default, true, FGameplayTagContainer(), FInstancedStruct());
		TestFalse(TEXT("empty source tags = ThisActor only"), WeaponBehavior->IsActive());
	});

	It("finds the DamageBehaviorsComponent through the interface, falling back to the actor itself", [this]()
	{
		if (!TestNotNull(TEXT("world"), F->World)) return;
		// AActor::ProcessEvent does not dispatch interface events before world actors are initialized.
		F->World->InitializeActorsForPlay(FURL());
		UDamageBehaviorsComponent* Elsewhere = F->AddComponent();

		ADBSTestRedirectActor* Redirected = F->World->SpawnActor<ADBSTestRedirectActor>();
		Redirected->Redirect = Elsewhere;
		TestTrue(TEXT("redirect target stored"), Redirected->Redirect.Get() == Elsewhere);
		TestTrue(TEXT("actor implements interface"), Redirected->GetClass()->ImplementsInterface(UDamageBehaviorsInterface::StaticClass()));
		TestTrue(TEXT("native interface override"), Redirected->ResolveDamageBehaviorsComponent_Implementation() == Elsewhere);
		TestTrue(TEXT("interface dispatch"), IDamageBehaviorsInterface::Execute_ResolveDamageBehaviorsComponent(Redirected) == Elsewhere);
		TestTrue(TEXT("interface redirect"), UDamageBehaviorsSystemBlueprintLibrary::FindDamageBehaviorsComponent(Redirected) == Elsewhere);

		ADBSTestRedirectActor* NullRedirect = F->World->SpawnActor<ADBSTestRedirectActor>();
		UDamageBehaviorsComponent* Own = F->AddComponent(NullRedirect);
		TestTrue(TEXT("interface returning null falls back to own component"), UDamageBehaviorsSystemBlueprintLibrary::FindDamageBehaviorsComponent(NullRedirect) == Own);

		UDamageBehaviorsComponent* Plain = F->AddComponent();
		TestTrue(TEXT("actor without interface"), UDamageBehaviorsSystemBlueprintLibrary::FindDamageBehaviorsComponent(Plain->GetOwner()) == Plain);
		TestNull(TEXT("null actor"), UDamageBehaviorsSystemBlueprintLibrary::FindDamageBehaviorsComponent(nullptr));
	});

	It("prefers notify source tags while retaining legacy source maps", [this]()
	{
		if (!TestNotNull(TEXT("world"), F->World)) return;
		F->World->InitializeActorsForPlay(FURL());
		UDamageBehaviorsComponent* Owner = F->AddComponent();
		UDamageBehaviorsComponent* Weapon = F->AddComponent();
		UDamageBehavior* LocalBehavior = FFixture::AddDefaultBehavior(Owner);
		UDamageBehavior* WeaponBehavior = FFixture::AddDefaultBehavior(Weapon);
		UDBSTestSourceFinder::Target = Weapon->GetOwner();
		Owner->AdditionalSources = { MakeDef(HandTag(), TEXT("TestHand")) };
		Owner->Init();
		USkeletalMeshComponent* Mesh = NewObject<USkeletalMeshComponent>(Owner->GetOwner());
		Owner->GetOwner()->AddInstanceComponent(Mesh);
		Mesh->RegisterComponent();
		UANS_InvokeDamageBehavior* Notify = NewObject<UANS_InvokeDamageBehavior>(F->World);
		Notify->Tag = DBSGameplayTags::TAG_DamageBehaviors_Default;
		Notify->TargetSources = { { DEFAULT_DAMAGE_BEHAVIOR_SOURCE, true } };
		Notify->TargetSourceTags.AddTag(HandTag());
		const FAnimNotifyEventReference EventReference;
		Notify->NotifyBegin(Mesh, nullptr, 1.0f, EventReference);
		TestTrue(TEXT("tag-selected weapon opens"), WeaponBehavior->IsActive());
		TestFalse(TEXT("legacy source ignored when tags set"), LocalBehavior->IsActive());
		Notify->NotifyEnd(Mesh, nullptr, EventReference);
		TestFalse(TEXT("tag-selected weapon closes"), WeaponBehavior->IsActive());
		Notify->TargetSourceTags.Reset();
		Notify->NotifyBegin(Mesh, nullptr, 1.0f, EventReference);
		TestTrue(TEXT("legacy source opens when tags empty"), LocalBehavior->IsActive());
		TestFalse(TEXT("weapon remains closed"), WeaponBehavior->IsActive());
		Notify->NotifyEnd(Mesh, nullptr, EventReference);
		TestFalse(TEXT("legacy source closes"), LocalBehavior->IsActive());
	});

	It("matches registrator sources by exact tag first and otherwise by legacy name", [this]()
	{
		FDBSHitRegistratorsToActivateSource Selection;
		Selection.SourceName = TEXT("Hand");
		Selection.SourceTag = HandTag();
		FDBSHitRegistratorsSource Source;
		Source.SourceName = TEXT("Hand");
		Source.SourceTag = OtherTag();
		TestFalse(TEXT("different valid tags override the same legacy name"), Selection.MatchesSource(Source));
		Source.SourceTag = HandTag();
		Source.SourceName = TEXT("DifferentName");
		TestTrue(TEXT("equal tags override different legacy names"), Selection.MatchesSource(Source));
		Source.SourceTag = FGameplayTag();
		Source.SourceName = TEXT("Hand");
		TestTrue(TEXT("legacy source falls back to name"), Selection.MatchesSource(Source));
		Selection.SourceTag = FGameplayTag();
		Source.SourceTag = HandTag();
		TestTrue(TEXT("legacy selection falls back to name"), Selection.MatchesSource(Source));
	});

	It("never drops HitRegistratorsToActivate rows that are not in settings", [this]()
	{
		UDamageBehavior* Behavior = NewObject<UDamageBehavior>();
		FDBSHitRegistratorsToActivateSource TagOnly;
		TagOnly.SourceTag = HandTag();
		TagOnly.HitRegistratorsNames = { TEXT("Blade") };
		FDBSHitRegistratorsToActivateSource Removed(TEXT("RemovedFromSettings"), { TEXT("Fist") });
		Behavior->HitRegistratorsToActivateBySource = { TagOnly, Removed };

		Behavior->SyncSourcesFromSettings();
		Behavior->SyncSourcesFromSettings();

		const TArray<FDBSHitRegistratorsToActivateSource>& Rows = Behavior->HitRegistratorsToActivateBySource;
		TestTrue(TEXT("ThisActor row added"), Rows.ContainsByPredicate([](const FDBSHitRegistratorsToActivateSource& R) { return R.SourceName == DEFAULT_DAMAGE_BEHAVIOR_SOURCE; }));
		TestTrue(TEXT("tag-only row kept"), Rows.ContainsByPredicate([](const FDBSHitRegistratorsToActivateSource& R) { return R.SourceTag.MatchesTagExact(HandTag()) && R.HitRegistratorsNames.Contains(TEXT("Blade")); }));
		TestTrue(TEXT("row of a removed source kept"), Rows.ContainsByPredicate([](const FDBSHitRegistratorsToActivateSource& R) { return R.SourceName == TEXT("RemovedFromSettings") && R.HitRegistratorsNames.Contains(TEXT("Fist")); }));
		TestEqual(TEXT("no duplicates after repeated sync"), Rows.Num(), 3);
	});
}

#endif
