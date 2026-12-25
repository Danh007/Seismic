#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "InputAction.h"
#include "SeismicInputConfig.generated.h"

/**
 * Struct pairing a specific Enhanced Input Action with a Gameplay Tag
 */
USTRUCT(BlueprintType)
struct FTaggedInputAction
{
    GENERATED_BODY()

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
    TObjectPtr<const UInputAction> InputAction = nullptr;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (Categories = "InputTag"))
    FGameplayTag InputTag;
};

/**
 * Data Asset holding the input configuration mappings for a character or context
 */
UCLASS(BlueprintType, Blueprintable)
class SEISMICCORE_API UInputConfig : public UDataAsset
{
    GENERATED_BODY()

public:
    // Finds the UInputAction bound to a specific Gameplay Tag
    const UInputAction* FindInputActionForTag(const FGameplayTag& InputTag, bool bLogNotFound = false) const;

    // List of input actions used by abilities
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (TitleProperty = "InputAction"))
    TArray<FTaggedInputAction> AbilityInputActions;

    // Maps to Native C++ functions (Move, Look...)
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (TitleProperty = "InputAction"))
    TArray<FTaggedInputAction> NativeInputActions;
};