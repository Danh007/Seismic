#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"

#include "SeismicAbilitySystemComponent.generated.h"

UCLASS()
class SEISMICCORE_API USeismicAbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()

public:
	// Called when an input tag action is Pressed
    void AbilityInputTagPressed(const FGameplayTag& InputTag);

    //Called when an input tag action is Released
    void AbilityInputTagReleased(const FGameplayTag& InputTag);
};
