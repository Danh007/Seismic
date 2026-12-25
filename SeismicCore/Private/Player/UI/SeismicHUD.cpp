// SeismicHUD.cpp
#include "Player/UI/SeismicHUD.h"
#include "Player/UI/SeismicHUDWidget.h"
#include "Blueprint/UserWidget.h"

void ASeismicHUD::CreateAndInitHUD(UAbilitySystemComponent* ASC)
{
    if (MainHUDWidget)
    {
        // Re-initialize if widget already exists (e.g., after respawn)
        MainHUDWidget->InitializeHUDWidget(ASC);
        return;
    }

    if (MainHUDWidgetClass && GetOwningPlayerController())
    {
        MainHUDWidget = CreateWidget<USeismicHUDWidget>(GetOwningPlayerController(), MainHUDWidgetClass);
        if (MainHUDWidget)
        {
            MainHUDWidget->AddToViewport();
            MainHUDWidget->InitializeHUDWidget(ASC);
        }
    }
}