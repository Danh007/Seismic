#include "Character/SeismicPlayerCharacter.h"
#include "Player/SeismicPlayerState.h"
#include "Input/SeismicInputComponent.h"
#include "Player/SeismicHeroComponent.h"
#include "GAS/SeismicAbilitySystemComponent.h"
#include "Player/SeismicCMC.h"

ASeismicPlayerCharacter::ASeismicPlayerCharacter(const FObjectInitializer& ObjectInitializer)
    : Super(ObjectInitializer)
{
    HeroComponent = CreateDefaultSubobject<USeismicHeroComponent>(TEXT("HeroComponent"));
}

UAbilitySystemComponent* ASeismicPlayerCharacter::GetAbilitySystemComponent() const
{
    // Route interface call directly to the Player State
    ASeismicPlayerState* PS = GetPlayerState<ASeismicPlayerState>();
    return PS ? PS->GetAbilitySystemComponent() : nullptr;
}

UInputComponent* ASeismicPlayerCharacter::CreatePlayerInputComponent()
{
    // Create the custom component
    USeismicInputComponent* SeismicInputComp = NewObject<USeismicInputComponent>(this, USeismicInputComponent::StaticClass(), TEXT("CustomInputComponent"));

    // Register component so the Engine connects hardware input delegates
    if (SeismicInputComp)
    {
        SeismicInputComp->RegisterComponent();
    }

    return SeismicInputComp;
}

void ASeismicPlayerCharacter::PossessedBy(AController* NewController)
{
    Super::PossessedBy(NewController);
    InitAbilityActorInfo();
}

void ASeismicPlayerCharacter::OnRep_PlayerState()
{
    Super::OnRep_PlayerState();
    InitAbilityActorInfo();
}

void ASeismicPlayerCharacter::InitAbilityActorInfo()
{
    ASeismicPlayerState* PS = GetPlayerState<ASeismicPlayerState>();
    if (!PS)
    {
        UE_LOG(LogTemp, Error, TEXT("[GAS Init] FAIL: PlayerState is NULL or not ASeismicPlayerState!"));
        return;
    }

    UAbilitySystemComponent* ASC = PS->GetAbilitySystemComponent();
    if (!ASC)
    {
        UE_LOG(LogTemp, Error, TEXT("[GAS Init] FAIL: ASC on PlayerState is NULL!"));
        return;
    }

    ASC->InitAbilityActorInfo(PS, this);
    UE_LOG(LogTemp, Warning, TEXT("[GAS Init] SUCCESS: ASC initialized for %s"), *GetName());

    if (HasAuthority())
    {
        UE_LOG(LogTemp, Warning, TEXT("[GAS Init] Granting %d Startup Abilities..."), StartupAbilities.Num());
        
        if (StartupAbilities.Num() == 0)
        {
            UE_LOG(LogTemp, Error, TEXT("[GAS Init] FAIL: StartupAbilities array is EMPTY!"));
        }

        PS->GrantAbilities(StartupAbilities);
    }

    // --- UI HOOK ---
    if (IsLocallyControlled())
    {
        if (ASeismicPlayerController* PC = Cast<ASeismicPlayerController>(GetController()))
        {
            if (ASeismicHUD* HUD = PC->GetHUD<ASeismicHUD>())
            {
                HUD->CreateAndInitHUD(ASC);
            }
        }
    }
}

void ASeismicPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    if (HeroComponent)
    {
        HeroComponent->InitializePlayerInput(PlayerInputComponent);
    }
}