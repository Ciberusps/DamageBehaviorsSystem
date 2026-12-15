// Pavel Penkov 2025 All Rights Reserved.

#include "DBSSourcesDataAsset.h"

#include "DamageBehaviorsSystemTypes.h"
#include "DBSGameplayTags.h"
#include "Misc/DataValidation.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(DBSSourcesDataAsset)

#define LOCTEXT_NAMESPACE "DBSSourcesDataAsset"

#if WITH_EDITOR
EDataValidationResult UDBSSourcesDataAsset::IsDataValid(FDataValidationContext& Context) const
{
	EDataValidationResult Result = Super::IsDataValid(Context);

	for (int32 i = 0; i < Sources.Num(); ++i)
	{
		const FDBSSourceDef& Def = Sources[i];
		if (!Def.HasIdentity())
		{
			Context.AddError(FText::Format(LOCTEXT("NoIdentity", "Source [{0}] has neither SourceTag nor LegacySourceName."), i));
			Result = EDataValidationResult::Invalid;
		}
		if (Def.SourceTag.MatchesTagExact(DBSGameplayTags::TAG_DamageBehaviors_Source_ThisActor)
			|| Def.LegacySourceName == DEFAULT_DAMAGE_BEHAVIOR_SOURCE)
		{
			Context.AddError(FText::Format(LOCTEXT("ThisActor", "Source [{0}] is ThisActor. ThisActor is always available and cannot be redefined."), i));
			Result = EDataValidationResult::Invalid;
		}
		for (int32 j = 0; j < i; ++j)
		{
			const FDBSSourceDef& Other = Sources[j];
			const bool bSameTag = Def.SourceTag.IsValid() && Def.SourceTag.MatchesTagExact(Other.SourceTag);
			const bool bSameName = !Def.LegacySourceName.IsEmpty() && Def.LegacySourceName == Other.LegacySourceName;
			if (bSameTag || bSameName)
			{
				Context.AddError(FText::Format(LOCTEXT("Duplicate", "Sources [{0}] and [{1}] have the same identity."), j, i));
				Result = EDataValidationResult::Invalid;
			}
		}
	}

	return Result;
}
#endif

#undef LOCTEXT_NAMESPACE
