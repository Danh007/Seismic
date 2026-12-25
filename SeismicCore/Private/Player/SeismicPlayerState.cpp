#include "Player/SeismicPlayerState.h"
#include "GAS/SeismicAbilitySystemComponent.h"
#include "GAS/SeismicHealthAttributeSet.h"
#include "Abilities/GameplayAbility.h"

ASeismicPlayerState::ASeismicPlayerState()
{
    SetNetUpdateFrequency(100.0f);

    SeismicAbilitySystemComp = CreateDefaultSubobject<USeismicAbilitySystemComponent>(TEXT("SeismicAbilitySystemComp"));
    SeismicAbilitySystemComp->SetIsReplicated(true);

    // Mixed mode is ideal for player-controlled pawns (client prediction + server authority)
    SeismicAbilitySystemComp->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);

    HealthSet = CreateDefaultSubobject<USeismicHealthAttributeSet>(TEXT("HealthSet"));
}

UAbilitySystemComponent* ASeismicPlayerState::GetAbilitySystemComponent() const
{
    return SeismicAbilitySystemComp;
}

void ASeismicPlayerState::GrantAbilities(const TArray<TSubclassOf<UGameplayAbility>>& AbilitiesToGrant)
{
    if (!HasAuthority())
    {
        UE_LOG(LogTemp, Error, TEXT("[GrantAbilities] FAIL: Not running on Server/Authority!"));
        return;
    }

    if (!SeismicAbilitySystemComp)
    {
        UE_LOG(LogTemp, Error, TEXT("[GrantAbilities] FAIL: SeismicAbilitySystemComp is NULL!"));
        return;
    }

    for (const TSubclassOf<UGameplayAbility>& AbilityClass : AbilitiesToGrant)
    {
        if (AbilityClass)
        {
            FGameplayAbilitySpec AbilitySpec(AbilityClass, 1, -1, this);
            FGameplayAbilitySpecHandle Handle = SeismicAbilitySystemComp->GiveAbility(AbilitySpec);
            
            UE_LOG(LogTemp, Warning, TEXT("[GrantAbilities] GRANTED: %s (Handle Valid: %s)"), 
                *AbilityClass->GetName(), 
                Handle.IsValid() ? TEXT("YES") : TEXT("NO"));
        }
        else
        {
            UE_LOG(LogTemp, Error, TEXT("[GrantAbilities] FAIL: Found a NULL ability entry in array!"));
        }
    }
}