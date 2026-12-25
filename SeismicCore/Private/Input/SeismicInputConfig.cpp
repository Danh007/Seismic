#include "Input/SeismicInputConfig.h"
#include "Log/Log.h"

const UInputAction* UInputConfig::FindInputActionForTag(const FGameplayTag& InputTag, bool bLogNotFound) const
{
    // Check Native Input Actions (Move, Look...)
    for (const FTaggedInputAction& Action : NativeInputActions)
    {
        if (Action.InputAction && Action.InputTag.MatchesTagExact(InputTag))
        {
            return Action.InputAction;
        }
    }

    // Check Ability Input Actions (Primary, Secondary, Abilities)
    for (const FTaggedInputAction& Action : AbilityInputActions)
    {
        if (Action.InputAction && Action.InputTag.MatchesTagExact(InputTag))
        {
            return Action.InputAction;
        }
    }

    if (bLogNotFound)
    {
        UE_LOG(LogSeismicCore, Warning, TEXT("Can't find InputAction for InputTag [%s] on InputConfig [%s]."), 
            *InputTag.ToString(), *GetNameSafe(this));
    }

    return nullptr;
}