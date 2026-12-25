#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "SeismicPlayerController.generated.h"

class UInputMappingContext;

UCLASS()
class SEISMICCORE_API ASeismicPlayerController : public APlayerController
{
    GENERATED_BODY()

public:
    ASeismicPlayerController();

protected:
    virtual void AcknowledgePossession(APawn* P) override;

    UPROPERTY(EditDefaultsOnly, Category = "Input")
    TObjectPtr<UInputMappingContext> DefaultMappingContext;

    UPROPERTY(EditDefaultsOnly, Category = "Input")
    int32 MappingPriority = 0;
};