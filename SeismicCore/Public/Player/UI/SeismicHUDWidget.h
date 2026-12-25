#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameplayEffectTypes.h"
#include "SeismicHUDWidget.generated.h"

class UAbilitySystemComponent;

UCLASS(Abstract)
class SEISMICCORE_API USeismicHUDWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    /** Main initialization hook called when GAS is ready on the local player */
    UFUNCTION(BlueprintCallable, Category = "Seismic|UI")
    void InitializeHUDWidget(UAbilitySystemComponent* InASC);

protected:
    /** Event for Blueprints to handle UI updates when Health changes */
    UFUNCTION(BlueprintImplementableEvent, Category = "Seismic|UI")
    void OnHealthChanged(float NewHealth, float MaxHealth);

    /** Event for Blueprints to respond when ASC is bound */
    UFUNCTION(BlueprintImplementableEvent, Category = "Seismic|UI")
    void OnHUDInitialized();

private:
    /** Callback bound to GAS attribute change delegate */
    void HandleHealthChanged(const FOnAttributeChangeData& Data);
    void HandleMaxHealthChanged(const FOnAttributeChangeData& Data);

    UPROPERTY()
    TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;
};