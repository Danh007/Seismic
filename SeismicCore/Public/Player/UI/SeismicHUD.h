// SeismicHUD.h
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "SeismicHUD.generated.h"

class USeismicHUDWidget;
class UAbilitySystemComponent;

UCLASS()
class SEISMICCORE_API ASeismicHUD : public AHUD
{
    GENERATED_BODY()

public:
    /** Called by PlayerController or Character when ASC is fully initialized */
    void CreateAndInitHUD(UAbilitySystemComponent* ASC);

protected:
    UPROPERTY(EditDefaultsOnly, Category = "Seismic|UI")
    TSubclassOf<USeismicHUDWidget> MainHUDWidgetClass;

    UPROPERTY()
    TObjectPtr<USeismicHUDWidget> MainHUDWidget;
};