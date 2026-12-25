#pragma once

#include "CoreMinimal.h"
#include "GameplayCueNotify_Static.h"
#include "GameplayTagContainer.h"
#include "GC_Knockback.generated.h"

UCLASS()
class SEISMICCORE_API UGC_Knockback : public UGameplayCueNotify_Static
{
	GENERATED_BODY()

public:
	UGC_Knockback();

	virtual bool OnExecute_Implementation(AActor* Target, const FGameplayCueParameters& Parameters) const override;
};