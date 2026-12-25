#include "Player/SeismicPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "Log/Log.h"

ASeismicPlayerController::ASeismicPlayerController(){}

void ASeismicPlayerController::AcknowledgePossession(APawn* P)
{
    Super::AcknowledgePossession(P);

    if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
    {
        if (DefaultMappingContext)
        {
            Subsystem->RemoveMappingContext(DefaultMappingContext);
            Subsystem->AddMappingContext(DefaultMappingContext, MappingPriority);
            UE_LOG(LogSeismicCore, Warning, TEXT("[Controller] Successfully added Mapping Context: %s"), *DefaultMappingContext->GetName());
        }
        else
        {
            UE_LOG(LogSeismicCore, Error, TEXT("[Controller] DefaultMappingContext is NULL on %s! Assign it in BP_SeismicPlayerController."), *GetName());
        }
    }
}