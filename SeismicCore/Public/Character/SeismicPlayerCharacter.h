#pragma once

#include "CoreMinimal.h"
#include "Character/SeismicCharacter.h"
#include "SeismicPlayerCharacter.generated.h"

class USeismicHeroComponent;

UCLASS()
class SEISMICCORE_API ASeismicPlayerCharacter : public ASeismicCharacter
{
    GENERATED_BODY()

public:
    ASeismicPlayerCharacter(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());


    virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
    virtual UInputComponent* CreatePlayerInputComponent() override;

    virtual void PossessedBy(AController* NewController) override;
    virtual void OnRep_PlayerState() override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

    USeismicHeroComponent* GetHeroComponent() const { return HeroComponent; }

private:
    void InitAbilityActorInfo();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
    TObjectPtr<USeismicHeroComponent> HeroComponent;

protected:
    // Array of abilities granted to this character on spawn/possession
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Seismic|Abilities")
    TArray<TSubclassOf<class UGameplayAbility>> StartupAbilities;

};