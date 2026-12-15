// Pavel Penkov 2025 All Rights Reserved.

#include "DBSSourceFinder.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(DBSSourceFinder)

AActor* UDBSSourceFinder::FindSource_Implementation(AActor* Owner) const
{
	return nullptr;
}

AActor* UDBSSourceFinder_ThisActor::FindSource_Implementation(AActor* Owner) const
{
	return Owner;
}
