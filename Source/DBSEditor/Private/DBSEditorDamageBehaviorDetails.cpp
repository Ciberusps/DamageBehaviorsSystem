// Pavel Penkov 2025 All Rights Reserved.

#include "DBSEditorDamageBehaviorDetails.h"

#include "DamageBehavior.h"
#include "DamageBehaviorsComponent.h"
#include "DetailWidgetRow.h"
#include "IDetailChildrenBuilder.h"
#include "PropertyHandle.h"
#include "Widgets/Text/STextBlock.h"
#include "PropertyHandle.h"
#include "Widgets/Text/STextBlock.h"
#include "Framework/MultiBox/MultiBoxBuilder.h"
#include "UObject/UnrealType.h"
#include "Widgets/Input/SComboButton.h"

namespace
{
	UDamageBehaviorsComponent* FindSourceComponent(const TSharedRef<IPropertyHandle>& Handle)
	{
		TArray<UObject*> OuterObjects;
		Handle->GetOuterObjects(OuterObjects);
		if (OuterObjects.Num() != 1)
		{
			return nullptr;
		}

		for (UObject* Object = OuterObjects[0]; Object; Object = Object->GetOuter())
		{
			if (UDamageBehaviorsComponent* Component = Cast<UDamageBehaviorsComponent>(Object))
			{
				return Component;
			}
		}
		return nullptr;
	}

	FText GetSourceLabel(const FGameplayTag& Tag, const FString& Name)
	{
		if (Tag.IsValid() && !Name.IsEmpty())
		{
			return FText::FromString(FString::Printf(TEXT("%s (%s)"), *Tag.ToString(), *Name));
		}
		return FText::FromString(Tag.IsValid() ? Tag.ToString() : (Name.IsEmpty() ? TEXT("None") : Name));
	}
}

void FDBSEditorDamageBehaviorDetails::CustomizeHeader(
	TSharedRef<IPropertyHandle> StructPropertyHandle,
	FDetailWidgetRow& HeaderRow,
	IPropertyTypeCustomizationUtils& /*StructCustomizationUtils*/
)
{
	// // Show the array-element name (e.g. “Sources[0]”, “Sources[1]”, …)
	// HeaderRow
	// .NameContent()
	// [
	// 	// this will draw exactly the parent array’s element label
	// 	StructPropertyHandle->CreatePropertyNameWidget()
	// ]
	// .ValueContent()
	// [
	// 	// no inline value widget for the struct itself
	// 	SNew(SBox)
	// 	.MinDesiredWidth(0)
	// ];
	// Skip the default struct header entirely
}

void FDBSEditorDamageBehaviorDetails::CustomizeChildren(
	TSharedRef<IPropertyHandle> StructPropertyHandle,
	IDetailChildrenBuilder& StructBuilder,
	IPropertyTypeCustomizationUtils& /*StructCustomizationUtils*/
)
{
	// 1) Read the SourceName so we can label the row
	FString SourceName;
	if (TSharedPtr<IPropertyHandle> NameHandle =
		StructPropertyHandle->GetChildHandle(GET_MEMBER_NAME_CHECKED(
			FDBSHitRegistratorsToActivateSource, SourceName)))
	{
		NameHandle->GetValue(SourceName);
	}
	// Tag identity wins in the label; the legacy name stays visible as its own row below
	TSharedPtr<IPropertyHandle> SourceTagHandle =
		StructPropertyHandle->GetChildHandle(GET_MEMBER_NAME_CHECKED(FDBSHitRegistratorsToActivateSource, SourceTag));
	if (SourceTagHandle.IsValid())
	{
		void* SourceTagData = nullptr;
		if (SourceTagHandle->GetValueData(SourceTagData) == FPropertyAccess::Success && SourceTagData)
		{
			const FGameplayTag& SourceTag = *static_cast<const FGameplayTag*>(SourceTagData);
			if (SourceTag.IsValid())
			{
				SourceName = SourceTag.ToString();
			}
		}
	}
	if (SourceName.IsEmpty())
	{
		SourceName = TEXT("UnnamedSource");
	}

	StructBuilder.AddCustomRow(FText::FromString(TEXT("Effective Source")))
	.NameContent()
	[
		SNew(STextBlock).Text(FText::FromString(TEXT("Effective Source")))
	]
	.ValueContent()
	.MinDesiredWidth(250.0f)
	[
		SNew(SComboButton)
		.IsEnabled_Lambda([StructPropertyHandle]()
		{
			void* Data = nullptr;
			return StructPropertyHandle->IsValidHandle() && StructPropertyHandle->GetProperty() && StructPropertyHandle->IsEditable()
				&& FindSourceComponent(StructPropertyHandle)
				&& StructPropertyHandle->GetValueData(Data) == FPropertyAccess::Success && Data;
		})
		.ToolTipText(FText::FromString(TEXT("Choose a source defined on this component. Selecting one explicitly replaces this row's source tag and legacy name; hit registrator selections are preserved. Unavailable for multiple objects or without an owning component.")))
		.ButtonContent()
		[
			SNew(STextBlock)
			.Text_Lambda([StructPropertyHandle]()
			{
				void* Data = nullptr;
				if (StructPropertyHandle->IsValidHandle()
					&& StructPropertyHandle->GetValueData(Data) == FPropertyAccess::Success && Data)
				{
					const FDBSHitRegistratorsToActivateSource& Row = *static_cast<const FDBSHitRegistratorsToActivateSource*>(Data);
					return GetSourceLabel(Row.SourceTag, Row.SourceName);
				}
				return FText::FromString(TEXT("Multiple Values"));
			})
		]
		.OnGetMenuContent_Lambda([StructPropertyHandle]() -> TSharedRef<SWidget>
		{
			FMenuBuilder MenuBuilder(true, nullptr);
			if (StructPropertyHandle->IsValidHandle())
			{
				if (const UDamageBehaviorsComponent* Component = FindSourceComponent(StructPropertyHandle))
				{
					for (const FDamageBehaviorsSource& Source : Component->BuildEffectiveSourceDefinitions())
					{
						const FGameplayTag Tag = Source.SourceTag;
						const FString Name = Source.SourceName;
						MenuBuilder.AddMenuEntry(
							GetSourceLabel(Tag, Name), FText::GetEmpty(), FSlateIcon(),
							FUIAction(FExecuteAction::CreateLambda([StructPropertyHandle, Tag, Name]()
							{
								void* Data = nullptr;
								if (!StructPropertyHandle->IsValidHandle() || !StructPropertyHandle->GetProperty() || !StructPropertyHandle->IsEditable()
									|| !FindSourceComponent(StructPropertyHandle)
									|| StructPropertyHandle->GetValueData(Data) != FPropertyAccess::Success || !Data)
								{
									return;
								}
								FDBSHitRegistratorsToActivateSource Updated = *static_cast<const FDBSHitRegistratorsToActivateSource*>(Data);
								Updated.SourceTag = Tag;
								Updated.SourceName = Name;
								FString Value;
								StructPropertyHandle->GetProperty()->ExportTextItem_Direct(Value, &Updated, nullptr, nullptr, PPF_None);
								StructPropertyHandle->SetValueFromFormattedString(Value);
							})));
					}
				}
			}
			return MenuBuilder.MakeWidget();
		})
	];

	// Preserve visibility of the legacy alias while allowing the source tag to be configured separately.
	if (TSharedPtr<IPropertyHandle> NameHandle =
		StructPropertyHandle->GetChildHandle(GET_MEMBER_NAME_CHECKED(FDBSHitRegistratorsToActivateSource, SourceName)))
	{
		StructBuilder.AddProperty(NameHandle.ToSharedRef())
			.DisplayName(FText::FromString(TEXT("Legacy Source Name")));
	}
	if (SourceTagHandle.IsValid())
	{
		StructBuilder.AddProperty(SourceTagHandle.ToSharedRef())
			.ToolTip(FText::FromString(TEXT("Tag identity of the source. When both sides have tags, they must match; otherwise the legacy source name is used.")));
	}

	// 2) Show the HitRegistratorsNames array using its built-in editor
	if (TSharedPtr<IPropertyHandle> ArrHandle =
		StructPropertyHandle->GetChildHandle(GET_MEMBER_NAME_CHECKED(
			FDBSHitRegistratorsToActivateSource, HitRegistratorsNames)))
	{
		StructBuilder.AddProperty(ArrHandle.ToSharedRef())
			.DisplayName(FText::FromString(SourceName))
			.ToolTip(FText::FromString(
				FString::Printf(TEXT("Registrator names for \"%s\""), *SourceName)))
			.ShowPropertyButtons(true);
	}

	if (TSharedPtr<IPropertyHandle> TagsHandle =
		StructPropertyHandle->GetChildHandle(GET_MEMBER_NAME_CHECKED(
			FDBSHitRegistratorsToActivateSource, HitRegistratorTags)))
	{
		StructBuilder.AddProperty(TagsHandle.ToSharedRef())
			.DisplayName(FText::FromString(FString::Printf(TEXT("%s Tags"), *SourceName)))
			.ToolTip(FText::FromString(TEXT("When set, tags replace name matching for this source.")));
	}
}