#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "AbilitySystemInterface.h"
#include "SeismicPlayerState.generated.h"

class USeismicAbilitySystemComponent;
class USeismicHealthAttributeSet;
class UGameplayAbility;

UCLASS()
class SEISMICCORE_API ASeismicPlayerState : public APlayerState, public IAbilitySystemInterface
{
    GENERATED_BODY()

public:
    ASeismicPlayerState();

    virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;


    USeismicAbilitySystemComponent* GetSeismicAbilitySystemComponent() const { return SeismicAbilitySystemComp; }


    USeismicHealthAttributeSet* GetHealthSet() const { return HealthSet; }

    // Grants an array of abilities to this PlayerState's ASC (Server-only)
    UFUNCTION(BlueprintCallable, Category = "Seismic|GAS")
    void GrantAbilities(const TArray<TSubclassOf<UGameplayAbility>>& AbilitiesToGrant);

private:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Seismic|GAS", meta = (AllowPrivateAccess = "true"))
    TObjectPtr<USeismicAbilitySystemComponent> SeismicAbilitySystemComp;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Seismic|Attributes", meta = (AllowPrivateAccess = "true"))
    TObjectPtr<USeismicHealthAttributeSet> HealthSet;
};