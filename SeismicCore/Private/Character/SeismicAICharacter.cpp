#include "Character/SeismicAICharacter.h"
#include "GAS/SeismicAbilitySystemComponent.h"
#include "GAS/SeismicHealthAttributeSet.h"

ASeismicAICharacter::ASeismicAICharacter()
{
    SeismicAbilitySystemComp = CreateDefaultSubobject<USeismicAbilitySystemComponent>(TEXT("SeismicAbilitySystemComp"));
    SeismicAbilitySystemComp->SetIsReplicated(true);

    // Set Minimal replication mode (Optimized for AI)
    SeismicAbilitySystemComp->SetReplicationMode(EGameplayEffectReplicationMode::Minimal);

    HealthSet = CreateDefaultSubobject<USeismicHealthAttributeSet>(TEXT("HealthSet"));
}

UAbilitySystemComponent* ASeismicAICharacter::GetAbilitySystemComponent() const
{
    return SeismicAbilitySystemComp;
}

void ASeismicAICharacter::BeginPlay()
{
    Super::BeginPlay();

    if (SeismicAbilitySystemComp)
    {
        SeismicAbilitySystemComp->InitAbilityActorInfo(this, this);
    }
}