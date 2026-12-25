#pragma once

#include "CoreMinimal.h"
#include "Character/SeismicCharacter.h"
#include "SeismicAICharacter.generated.h"

class USeismicAbilitySystemComponent;
class USeismicHealthAttributeSet;

UCLASS()
class SEISMICCORE_API ASeismicAICharacter : public ASeismicCharacter
{
    GENERATED_BODY()

public:
    ASeismicAICharacter();

    virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

    /** Direct typed access to our specific ASC */
    USeismicAbilitySystemComponent* GetSeismicAbilitySystemComponent() const { return SeismicAbilitySystemComp; }

    /** Direct typed access to our specific Health Set */
    USeismicHealthAttributeSet* GetHealthSet() const { return HealthSet; }

protected:
    virtual void BeginPlay() override;

private:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Abilities", meta = (AllowPrivateAccess = "true"))
    TObjectPtr<USeismicAbilitySystemComponent> SeismicAbilitySystemComp;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Attributes", meta = (AllowPrivateAccess = "true"))
    TObjectPtr<USeismicHealthAttributeSet> HealthSet;
};