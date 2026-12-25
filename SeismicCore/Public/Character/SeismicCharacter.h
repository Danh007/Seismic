#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AbilitySystemInterface.h"
#include "GameFramework/Character.h"
#include "Interfaces/SeismicKnockbackReceiverInterface.h"
#include "Utility/SeismicTypes.h"

#include "SeismicCharacter.generated.h"

class UAbilitySystemComponent;

UCLASS(Abstract)
class SEISMICCORE_API ASeismicCharacter : public ACharacter, public IAbilitySystemInterface, public ISeismicKnockbackReceiverInterface
{
    GENERATED_BODY()

public:
    ASeismicCharacter(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

    //~ Begin IAbilitySystemInterface
    // Must be overridden by child classes (Player gets from PlayerState, AI gets from self)
    virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
    //~ End IAbilitySystemInterface

    //~ Begin ISeismicKnockbackReceiverInterface
    virtual void ReceiveKnockback_Implementation(const FSeismicImpactData& ImpactData) override;
    //~ End ISeismicKnockbackReceiverInterface

    // -------------------------------------------------------------------
    // Shared Movement API
    // -------------------------------------------------------------------

    /** Strongly-typed getter for Blueprint & C++ (No duplicate details panel exposure) */
    UFUNCTION(BlueprintPure, Category = "Seismic|Movement")
    USeismicCMC* GetSeismicCMC() const;
    // -------------------------------------------------------------------
    // Shared Character API
    // -------------------------------------------------------------------

    /** Returns current health from whichever ASC is active */
    UFUNCTION(BlueprintCallable, Category = "Seismic|Character")
    virtual float GetHealth() const;

    /** Returns max health from whichever ASC is active */
    UFUNCTION(BlueprintCallable, Category = "Seismic|Character")
    virtual float GetMaxHealth() const;

    /** Helper to check if health is above zero */
    UFUNCTION(BlueprintCallable, Category = "Seismic|Character")
    virtual bool IsAlive() const;

protected:
    virtual void BeginPlay() override;
};
