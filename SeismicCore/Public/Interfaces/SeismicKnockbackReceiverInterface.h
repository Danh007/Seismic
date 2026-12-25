#pragma once

#include "UObject/Interface.h"
#include "SeismicKnockbackReceiverInterface.generated.h"

UINTERFACE(MinimalAPI, Blueprintable)
class USeismicKnockbackReceiverInterface : public UInterface
{
    GENERATED_BODY()
};

class SEISMICCORE_API ISeismicKnockbackReceiverInterface
{
    GENERATED_BODY()

public:
    /** Triggers a knockback reaction on the receiving object */
    UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Seismic|Impact")
    void ReceiveKnockback(const FSeismicImpactData& ImpactData);
};