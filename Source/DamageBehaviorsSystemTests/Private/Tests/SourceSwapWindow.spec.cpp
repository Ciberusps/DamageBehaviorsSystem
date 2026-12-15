// Forwarded windows stay bound to the source on which they were opened.
#include "SourceTestObjects.h"
#include "DamageBehaviorsComponent.h"
#include "DBSGameplayTags.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameplayTagsManager.h"
#include "Misc/AutomationTest.h"
#include "UObject/GarbageCollection.h"
#include "UObject/StrongObjectPtr.h"

#if WITH_EDITOR && WITH_DEV_AUTOMATION_TESTS

namespace DBSSourceSwapWindowTests
{
	FGameplayTag HandTag()
	{
		return UGameplayTagsManager::Get().AddNativeGameplayTag(FName(TEXT("DamageBehaviors.Source.TestHand")));
	}

	class FFixture
	{
	public:
		UWorld* World = nullptr;

		FFixture()
		{
			UDBSTestSourceFinder::Target.Reset();
			if (!GEngine) return;
			World = UWorld::CreateWorld(EWorldType::Game, false);
			if (World) GEngine->CreateNewWorldContext(EWorldType::Game).SetCurrentWorld(World);
		}

		~FFixture()
		{
			UDBSTestSourceFinder::Target.Reset();
			if (World && GEngine)
			{
				GEngine->DestroyWorldContext(World);
				World->DestroyWorld(false);
			}
		}

		UDamageBehaviorsComponent* AddComponent() const
		{
			AActor* Actor = World->SpawnActor<AActor>();
			if (!Actor) return nullptr;
			UDamageBehaviorsComponent* Component = NewObject<UDamageBehaviorsComponent>(Actor);
			Actor->AddInstanceComponent(Component);
			Component->bUseLegacyGlobalEvaluators = false;
			return Component;
		}

		static UDamageBehavior* AddBehavior(UDamageBehaviorsComponent* Component)
		{
			UDamageBehavior* Behavior = NewObject<UDamageBehavior>(Component);
			Behavior->Description = TEXT("DmgBehDefault");
			Behavior->Tags.AddTag(DBSGameplayTags::TAG_DamageBehaviors_Default);
			Component->DamageBehaviorsList.Add(Behavior);
			return Behavior;
		}

		static void ConfigureSource(UDamageBehaviorsComponent* Owner)
		{
			FDBSSourceDef Source;
			Source.SourceTag = HandTag();
			Source.LegacySourceName = TEXT("TestHand");
			Source.FinderClass = UDBSTestSourceFinder::StaticClass();
			Owner->AdditionalSources = { Source };
			Owner->Init();
		}

		static void Invoke(UDamageBehaviorsComponent* Owner, bool bActivate, bool bUseTags)
		{
			if (bUseTags)
			{
				Owner->InvokeDamageBehaviorByTagFromSources(DBSGameplayTags::TAG_DamageBehaviors_Default,
					bActivate, FGameplayTagContainer(HandTag()), FInstancedStruct());
			}
			else
			{
				Owner->InvokeDamageBehavior(TEXT("DmgBehDefault"), bActivate, { TEXT("TestHand") }, FInstancedStruct());
			}
		}
	};
}

BEGIN_DEFINE_SPEC(FDBSSourceSwapWindowSpec, "DamageBehaviorsSystem.Sources.SwapWindow",
	EAutomationTestFlags::ProductFilter | EAutomationTestFlags_ApplicationContextMask)
	TUniquePtr<DBSSourceSwapWindowTests::FFixture> F;
END_DEFINE_SPEC(FDBSSourceSwapWindowSpec)

void FDBSSourceSwapWindowSpec::Define()
{
	using namespace DBSSourceSwapWindowTests;
	BeforeEach([this]() { F = MakeUnique<FFixture>(); });
	AfterEach([this]() { F.Reset(); });

	It("closes the original weapon after a swap and opens the next window on the new weapon", [this]()
	{
		if (!TestNotNull(TEXT("world"), F->World)) return;
		for (bool bOpenWithTags : { false, true })
		{
			UDamageBehaviorsComponent* Owner = F->AddComponent();
			UDamageBehaviorsComponent* Weapon1 = F->AddComponent();
			UDamageBehaviorsComponent* Weapon2 = F->AddComponent();
			if (!TestNotNull(TEXT("owner"), Owner) || !TestNotNull(TEXT("weapon 1"), Weapon1) || !TestNotNull(TEXT("weapon 2"), Weapon2)) return;
			UDamageBehavior* Behavior1 = FFixture::AddBehavior(Weapon1);
			UDamageBehavior* Behavior2 = FFixture::AddBehavior(Weapon2);
			TStrongObjectPtr<UDBSTestInvokeEndObserver> Observer1(NewObject<UDBSTestInvokeEndObserver>());
			TStrongObjectPtr<UDBSTestInvokeEndObserver> Observer2(NewObject<UDBSTestInvokeEndObserver>());
			Behavior1->OnInvokeEnd.AddDynamic(Observer1.Get(), &UDBSTestInvokeEndObserver::OnEnd);
			Behavior2->OnInvokeEnd.AddDynamic(Observer2.Get(), &UDBSTestInvokeEndObserver::OnEnd);
			FFixture::ConfigureSource(Owner);

			UDBSTestSourceFinder::Target = Weapon1->GetOwner();
			FFixture::Invoke(Owner, true, bOpenWithTags);
			TestTrue(TEXT("weapon 1 opened"), Behavior1->IsActive());
			TestFalse(TEXT("weapon 2 remains closed"), Behavior2->IsActive());

			UDBSTestSourceFinder::Target = Weapon2->GetOwner();
			FFixture::Invoke(Owner, true, bOpenWithTags);
			TestTrue(TEXT("repeated begin keeps original window"), Behavior1->IsActive());
			TestFalse(TEXT("repeated begin does not transfer to replacement"), Behavior2->IsActive());
			// Close using the other selector to exercise legacy/tag aliases in both directions.
			FFixture::Invoke(Owner, false, !bOpenWithTags);
			TestFalse(TEXT("weapon 1 closed after swap"), Behavior1->IsActive());
			TestEqual(TEXT("weapon 1 ended once"), Observer1->EndCount, 1);
			TestFalse(TEXT("weapon 2 remains inactive"), Behavior2->IsActive());
			TestEqual(TEXT("weapon 2 received no spurious end"), Observer2->EndCount, 0);

			FFixture::Invoke(Owner, false, bOpenWithTags);
			FFixture::Invoke(Owner, false, !bOpenWithTags);
			TestEqual(TEXT("duplicate End does not close weapon 1 twice"), Observer1->EndCount, 1);
			TestEqual(TEXT("duplicate End does not reach replacement"), Observer2->EndCount, 0);

			FFixture::Invoke(Owner, true, bOpenWithTags);
			TestFalse(TEXT("weapon 1 stays closed"), Behavior1->IsActive());
			TestTrue(TEXT("next window opens on weapon 2"), Behavior2->IsActive());
			FFixture::Invoke(Owner, false, !bOpenWithTags);
			TestFalse(TEXT("weapon 2 closes"), Behavior2->IsActive());
			TestEqual(TEXT("weapon 1 still ended once"), Observer1->EndCount, 1);
			TestEqual(TEXT("weapon 2 ended once"), Observer2->EndCount, 1);
		}
	});

	It("refreshes the owner's foreign hitboxes only between windows", [this]()
	{
		if (!TestNotNull(TEXT("world"), F->World)) return;
		UDamageBehaviorsComponent* Owner = F->AddComponent();
		AActor* Weapon1 = F->World->SpawnActor<AActor>();
		AActor* Weapon2 = F->World->SpawnActor<AActor>();
		if (!TestNotNull(TEXT("owner"), Owner) || !TestNotNull(TEXT("weapon 1"), Weapon1) || !TestNotNull(TEXT("weapon 2"), Weapon2)) return;
		auto AddBlade = [](AActor* Weapon)
		{
			UCapsuleHitRegistrator* Blade = NewObject<UCapsuleHitRegistrator>(Weapon, TEXT("Blade"));
			Weapon->AddInstanceComponent(Blade);
			Weapon->SetRootComponent(Blade);
			Blade->RegisterComponent();
			return Blade;
		};
		UCapsuleHitRegistrator* Blade1 = AddBlade(Weapon1);
		UCapsuleHitRegistrator* Blade2 = AddBlade(Weapon2);
		UDamageBehavior* Behavior = FFixture::AddBehavior(Owner);
		FDBSHitRegistratorsToActivateSource Selection(TEXT("TestHand"), { TEXT("Blade") });
		Selection.SourceTag = HandTag();
		Behavior->HitRegistratorsToActivateBySource = { Selection };
		FFixture::ConfigureSource(Owner); // No weapon at Init.
		const auto Invoke = [&](bool bOpen)
		{
			Owner->InvokeDamageBehaviorByTag(DBSGameplayTags::TAG_DamageBehaviors_Default, bOpen, {}, {});
		};
		UDBSTestSourceFinder::Target = Weapon1;
		Invoke(true);
		TestTrue(TEXT("first blade acquired after Init"), Blade1->IsHitRegistrationEnabled());
		UDBSTestSourceFinder::Target = Weapon2;
		Invoke(false);
		TestFalse(TEXT("original blade disabled after swap"), Blade1->IsHitRegistrationEnabled());
		TestFalse(TEXT("replacement blade was not activated"), Blade2->IsHitRegistrationEnabled());
		Invoke(true);
		TestTrue(TEXT("next window uses replacement blade"), Blade2->IsHitRegistrationEnabled());
		TestFalse(TEXT("original blade stays disabled"), Blade1->IsHitRegistrationEnabled());
		Invoke(false);
		TestFalse(TEXT("replacement blade disabled on close"), Blade2->IsHitRegistrationEnabled());
	});

	It("closes a non-default behavior by its legacy name after opening by tag", [this]()
	{
		if (!TestNotNull(TEXT("world"), F->World)) return;
		UDamageBehaviorsComponent* Owner = F->AddComponent();
		UDamageBehaviorsComponent* Weapon1 = F->AddComponent();
		UDamageBehaviorsComponent* Weapon2 = F->AddComponent();
		if (!TestNotNull(TEXT("owner"), Owner) || !TestNotNull(TEXT("weapon 1"), Weapon1) || !TestNotNull(TEXT("weapon 2"), Weapon2)) return;
		const FGameplayTag AttackTag = UGameplayTagsManager::Get().AddNativeGameplayTag(FName(TEXT("DamageBehaviors.TestAttack")));
		UDamageBehavior* First = FFixture::AddBehavior(Weapon1);
		UDamageBehavior* Second = FFixture::AddBehavior(Weapon2);
		First->Description = Second->Description = TEXT("LegacyAttack");
		First->Tags.Reset();
		Second->Tags.Reset();
		First->Tags.AddTag(AttackTag);
		Second->Tags.AddTag(AttackTag);
		FFixture::ConfigureSource(Owner);
		UDBSTestSourceFinder::Target = Weapon1->GetOwner();
		Owner->InvokeDamageBehaviorByTagFromSources(AttackTag, true, FGameplayTagContainer(HandTag()), FInstancedStruct());
		TestTrue(TEXT("original behavior opens"), First->IsActive());
		UDBSTestSourceFinder::Target = Weapon2->GetOwner();
		Owner->InvokeDamageBehavior(TEXT("LegacyAttack"), false, { TEXT("TestHand") }, FInstancedStruct());
		TestFalse(TEXT("original behavior closes by name"), First->IsActive());
		TestFalse(TEXT("replacement remains closed"), Second->IsActive());
	});

	It("does not redirect a destroyed source's close to the replacement", [this]()
	{
		if (!TestNotNull(TEXT("world"), F->World)) return;
		UDamageBehaviorsComponent* Owner = F->AddComponent();
		UDamageBehaviorsComponent* Weapon1 = F->AddComponent();
		UDamageBehaviorsComponent* Weapon2 = F->AddComponent();
		if (!TestNotNull(TEXT("owner"), Owner) || !TestNotNull(TEXT("weapon 1"), Weapon1) || !TestNotNull(TEXT("weapon 2"), Weapon2)) return;
		UDamageBehavior* Behavior1 = FFixture::AddBehavior(Weapon1);
		UDamageBehavior* Behavior2 = FFixture::AddBehavior(Weapon2);
		TStrongObjectPtr<UDBSTestInvokeEndObserver> Observer2(NewObject<UDBSTestInvokeEndObserver>());
		Behavior2->OnInvokeEnd.AddDynamic(Observer2.Get(), &UDBSTestInvokeEndObserver::OnEnd);
		FFixture::ConfigureSource(Owner);

		UDBSTestSourceFinder::Target = Weapon1->GetOwner();
		FFixture::Invoke(Owner, true, true);
		TestTrue(TEXT("weapon 1 opened"), Behavior1->IsActive());
		TWeakObjectPtr<UDamageBehavior> DestroyedBehavior = Behavior1;
		Weapon1->GetOwner()->Destroy();
		UDBSTestSourceFinder::Target = Weapon2->GetOwner();
		CollectGarbage(RF_NoFlags);
		if (!TestFalse(TEXT("destroyed weapon behavior collected"), DestroyedBehavior.IsValid())) return;

		FFixture::Invoke(Owner, false, false);
		FFixture::Invoke(Owner, false, true);
		TestEqual(TEXT("replacement received no spurious end, even on duplicate close"), Observer2->EndCount, 0);
		TestFalse(TEXT("replacement remains closed"), Behavior2->IsActive());
		FFixture::Invoke(Owner, true, false);
		TestTrue(TEXT("replacement can open a new window"), Behavior2->IsActive());
		FFixture::Invoke(Owner, false, true);
		TestFalse(TEXT("replacement window closes"), Behavior2->IsActive());
		TestEqual(TEXT("replacement ends exactly once"), Observer2->EndCount, 1);
	});
}

#endif
