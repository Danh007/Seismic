#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"
#include "InputActionValue.h"
#include "SeismicHeroComponent.generated.h"

class UInputConfig;
class USeismicAbilitySystemComponent;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class SEISMICCORE_API USeismicHeroComponent : public UActorComponent
{
    GENERATED_BODY()

public:    
    USeismicHeroComponent();

    // Binds input actions from our InputConfig to native movement and GAS callbacks
    void InitializePlayerInput(UInputComponent* PlayerInputComponent);

    template<class T = APawn>
    T* GetPawn() const
    {
        return Cast<T>(GetOwner());
    }

protected:
    void Input_Move(const FInputActionValue& InputActionValue);

    void Input_Look(const FInputActionValue& InputActionValue);

    // GAS Ability Press Callback
    void Input_AbilityTagPressed(FGameplayTag InputTag);

    // GAS Ability Release Callback
    void Input_AbilityTagReleased(FGameplayTag InputTag);

private:
	/** Helper to get our custom ASC through the pawn interface */
    USeismicAbilitySystemComponent* GetSeismicAbilitySystemComponent() const;

    // Data Asset containing all Input Action <-> Gameplay Tag mappings
    UPROPERTY(EditDefaultsOnly, Category = "Input")
    TObjectPtr<const UInputConfig> InputConfig;
};