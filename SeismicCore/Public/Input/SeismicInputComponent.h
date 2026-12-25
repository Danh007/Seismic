#pragma once

#include "CoreMinimal.h"
#include "EnhancedInputComponent.h"
#include "GameplayTagContainer.h"
#include "Input/SeismicInputConfig.h"
#include "Log/Log.h"
#include "SeismicInputComponent.generated.h"

UCLASS()
class SEISMICCORE_API USeismicInputComponent : public UEnhancedInputComponent
{
    GENERATED_BODY()

public:
    USeismicInputComponent() = default;

    template<class UserClass, typename FuncType>
    void BindNativeAction(const UInputConfig* InputConfig, const FGameplayTag& InputTag, ETriggerEvent TriggerEvent, UserClass* Object, FuncType Func)
    {
        check(InputConfig);

        if (const UInputAction* IA = InputConfig->FindInputActionForTag(InputTag))
        {
            BindAction(IA, TriggerEvent, Object, Func);
            UE_LOG(LogSeismicCore, Warning, TEXT("[InputComponent] Successfully bound Action [%s] for Tag [%s]"), *IA->GetName(), *InputTag.ToString());
        }
        else
        {
            UE_LOG(LogSeismicCore, Error, TEXT("[InputComponent] Failed to find UInputAction for Tag [%s]! Check DA_InputConfig."), *InputTag.ToString());
        }
    }

    template<class UserClass, typename PressedFuncType, typename ReleasedFuncType>
    void BindAbilityActions(const UInputConfig* InputConfig, UserClass* Object, PressedFuncType PressedFunc, ReleasedFuncType ReleasedFunc)
    {
        check(InputConfig);

        if (InputConfig->AbilityInputActions.IsEmpty())
        {
            UE_LOG(LogSeismicCore, Warning, TEXT("[InputComponent] AbilityInputActions array in DA_InputConfig is EMPTY!"));
            return;
        }

        for (const FTaggedInputAction& Action : InputConfig->AbilityInputActions)
        {
            if (Action.InputAction && Action.InputTag.IsValid())
            {
                if (PressedFunc)
                {
                    BindAction(Action.InputAction, ETriggerEvent::Triggered, Object, PressedFunc, Action.InputTag);
                }

                if (ReleasedFunc)
                {
                    BindAction(Action.InputAction, ETriggerEvent::Completed, Object, ReleasedFunc, Action.InputTag);
                    BindAction(Action.InputAction, ETriggerEvent::Canceled, Object, ReleasedFunc, Action.InputTag);
                }

                UE_LOG(LogSeismicCore, Warning, TEXT("[InputComponent] Successfully bound Ability Action [%s] for Tag [%s]"), 
                    *Action.InputAction->GetName(), 
                    *Action.InputTag.ToString());
            }
            else
            {
                UE_LOG(LogSeismicCore, Error, TEXT("[InputComponent] Failed to bind Ability Action! InputAction is %s, InputTag [%s] is %s."),
                    Action.InputAction ? *Action.InputAction->GetName() : TEXT("NULL"),
                    *Action.InputTag.ToString(),
                    Action.InputTag.IsValid() ? TEXT("Valid") : TEXT("INVALID"));
            }
        }
    }
};