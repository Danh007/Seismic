#include "Character/SeismicCharacter.h"
#include "AbilitySystemComponent.h"
#include "GAS/SeismicHealthAttributeSet.h"
#include "Player/SeismicCMC.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "Abilities/GameplayAbilityTypes.h"

ASeismicCharacter::ASeismicCharacter(const FObjectInitializer& ObjectInitializer)
    : Super(ObjectInitializer.SetDefaultSubobjectClass<USeismicCMC>(ACharacter::CharacterMovementComponentName)) // <--- HERE
{
    PrimaryActorTick.bCanEverTick = false;
    PrimaryActorTick.bStartWithTickEnabled = false;
}

void ASeismicCharacter::BeginPlay()
{
    Super::BeginPlay();
}

UAbilitySystemComponent* ASeismicCharacter::GetAbilitySystemComponent() const
{
    // Default implementation returns null.
    // Derived classes MUST override this to supply their specific ASC pointer.
    return nullptr;
}

void ASeismicCharacter::ReceiveKnockback_Implementation(const FSeismicImpactData& ImpactData)
{
    // Guard: Only run on Server or Locally Controlled Client (for prediction)
    if (!HasAuthority() && !IsLocallyControlled())
    {
        return;
    }

    USeismicCMC* SeismicCMC = Cast<USeismicCMC>(GetCharacterMovement());
    if (!SeismicCMC) return;

    // Compute Deterministic Direction Vector from Hit Result Snapshot
    FVector Direction = FVector::ZeroVector;

    if (ImpactData.HitResult.bBlockingHit)
    {
        // ImpactPoint - TraceStart gives the exact direction outward from the explosion origin
        Direction = ImpactData.HitResult.ImpactPoint - ImpactData.HitResult.TraceStart;
    }
    else
    {
        // Fallback to Origin if no blocking hit location is available
        Direction = GetActorLocation() - ImpactData.Origin;
    }

    Direction = Direction.GetSafeNormal();

    // Construct Root Motion Source
    TSharedPtr<FRootMotionSource_ConstantForce> ConstantForce = MakeShared<FRootMotionSource_ConstantForce>();
    ConstantForce->InstanceName = FName("ExplosionKnockback");
    ConstantForce->Priority = 5;
    ConstantForce->Duration = ImpactData.Duration;
    ConstantForce->Force = Direction * ImpactData.Force;
    
    // Smooth networking settings
    ConstantForce->AccumulateMode = ERootMotionAccumulateMode::Additive;
    ConstantForce->FinishVelocityParams.Mode = ERootMotionFinishVelocityMode::MaintainLastRootMotionVelocity;

    // Force movement mode to Falling on frame 0
    SeismicCMC->SetMovementMode(MOVE_Falling);

    // Apply RMS directly
    SeismicCMC->ApplyRootMotionSource(ConstantForce);
}

float ASeismicCharacter::GetHealth() const
{
    if (const UAbilitySystemComponent* ASC = GetAbilitySystemComponent())
    {
        // Query the HealthAttributeSet registered on the active ASC, regardless of where it lives
        if (const USeismicHealthAttributeSet* HealthSet = ASC->GetSet<USeismicHealthAttributeSet>())
        {
            return HealthSet->GetHealth();
        }
    }
    return 0.0f;
}

float ASeismicCharacter::GetMaxHealth() const
{
    if (const UAbilitySystemComponent* ASC = GetAbilitySystemComponent())
    {
        if (const USeismicHealthAttributeSet* HealthSet = ASC->GetSet<USeismicHealthAttributeSet>())
        {
            return HealthSet->GetMaxHealth();
        }
    }
    return 0.0f;
}

bool ASeismicCharacter::IsAlive() const
{
    return GetHealth() > 0.0f;
}

USeismicCMC* ASeismicCharacter::GetSeismicCMC() const
{
    return Cast<USeismicCMC>(GetCharacterMovement());
}
