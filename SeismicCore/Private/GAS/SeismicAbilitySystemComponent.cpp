#include "GAS/SeismicAbilitySystemComponent.h"
#include "Abilities/GameplayAbility.h"
#include "Log/Log.h"

void USeismicAbilitySystemComponent::AbilityInputTagPressed(const FGameplayTag& InputTag)
{
    if (!InputTag.IsValid())
    {
        return;
    }

    // Loop through all abilities currently granted to the player
    for (FGameplayAbilitySpec& Spec : GetActivatableAbilities())
    {
        // Check if the ability asset itself contains the matching input tag
        if (Spec.Ability && Spec.Ability->GetAssetTags().HasTagExact(InputTag))
        {
            // Mark the spec input flag as pressed (used for held abilities)
            Spec.InputPressed = true;
            UE_LOG(LogSeismicCore, Warning, TEXT("[+] Ability Pressed:%s"), *Spec.Ability->GetName());

            if (Spec.IsActive())
            {
                AbilitySpecInputPressed(Spec);

                // Forward press event to instanced abilities with their Prediction Keys
                for (UGameplayAbility* ActiveAbility : Spec.GetAbilityInstances())
                {
                    if (ActiveAbility && ActiveAbility->IsActive())
                    {
                        InvokeReplicatedEvent(
                            EAbilityGenericReplicatedEvent::InputPressed,
                            Spec.Handle,
                            ActiveAbility->GetCurrentActivationInfo().GetActivationPredictionKey()
                        );
                    }
                }
            }
            else
            {
                TryActivateAbility(Spec.Handle);
            }
        }
    }
}

void USeismicAbilitySystemComponent::AbilityInputTagReleased(const FGameplayTag& InputTag)
{
    if (!InputTag.IsValid())
    {
        return;
    }

    // Loop through all abilities currently granted to the player (At most 15...)
    for (FGameplayAbilitySpec& Spec : GetActivatableAbilities())
    {
        // Check if the ability asset itself contains the matching input tag
        if (Spec.Ability && Spec.Ability->GetAssetTags().HasTagExact(InputTag))
        {
            // Clear the input pressed flag
            Spec.InputPressed = false;

            if (Spec.IsActive())
            {
                AbilitySpecInputReleased(Spec);

                // Loop through all the instanced abilities of a spacific ability (at most 1 or 2, mostly 0)
                for (UGameplayAbility* ActiveAbility : Spec.GetAbilityInstances())
                {
                    if (ActiveAbility && ActiveAbility->IsActive())
                    {
                        UE_LOG(LogSeismicCore, Warning, TEXT("[-] Ability Released:%s"), *ActiveAbility->GetClass()->GetName());
                        InvokeReplicatedEvent(
                            EAbilityGenericReplicatedEvent::InputReleased,
                            Spec.Handle,
                            ActiveAbility->GetCurrentActivationInfo().GetActivationPredictionKey()
                        );
                    }
                }
            }
        }
    }
}