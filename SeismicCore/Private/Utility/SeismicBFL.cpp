#include "Utility/SeismicBFL.h"
#include "Player/SeismicCMC.h"
#include "Abilities/GameplayAbility.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

float USeismicBFL::EvaluateBlastFeel(float Value, float MaxRange, float LerpA, const FRuntimeFloatCurve& Curve)
{
	const float NormalizedTime = (MaxRange > 0.0f) ? FMath::Clamp(Value / MaxRange, 0.0f, 1.0f) : 0.0f;
	float CurveAlpha = 0.0f;
	if (const FRichCurve* RichCurve = Curve.GetRichCurveConst())
	{
		CurveAlpha = RichCurve->Eval(NormalizedTime);
	}
	return FMath::Lerp(LerpA, 0.0f, CurveAlpha);
}

USeismicCMC* USeismicBFL::GetSeismicCMC(const UGameplayAbility* Ability)
{
	if (!Ability) return nullptr;
	AActor* AvatarActor = Ability->GetAvatarActorFromActorInfo();
	if (ACharacter* Character = Cast<ACharacter>(AvatarActor))
	{
		return Cast<USeismicCMC>(Character->GetCharacterMovement());
	}

	return nullptr;
}

FVector USeismicBFL::RedirectVelocity2D(const FVector& CurrentVelocity, const FVector& TargetDirection, float InterpSpeed, float DeltaTime)
{
    const FVector Vel2D = FVector(CurrentVelocity.X, CurrentVelocity.Y, 0.0f);
    const float Speed2D = Vel2D.Size();

    if (Speed2D <= KINDA_SMALL_NUMBER || InterpSpeed <= 0.0f || TargetDirection.IsNearlyZero())
    {
        return CurrentVelocity;
    }

    const FVector CurrentVelDir2D = Vel2D / Speed2D;
    const FVector TargetInputDir2D = TargetDirection.GetSafeNormal2D();

    // True frame-rate independent exponential alpha
    const float FrameIndependentAlpha = 1.0f - FMath::Exp(-InterpSpeed * DeltaTime);

    // Lerp vector direction with explicit tolerance and fallback vector
    const FVector RedirectedDir2D = FMath::Lerp(CurrentVelDir2D, TargetInputDir2D, FrameIndependentAlpha)
                                        .GetSafeNormal2D(KINDA_SMALL_NUMBER, CurrentVelDir2D);

    return FVector(RedirectedDir2D.X * Speed2D, RedirectedDir2D.Y * Speed2D, CurrentVelocity.Z);
}

void USeismicBFL::ApplySeismicKnockback(ACharacter* TargetCharacter, FVector BlastOrigin, float BaseKnockbackForce, UCurveFloat* FalloffCurve, float MaxDistance, float ForceDuration)
{
    if (!TargetCharacter) {return;}
    UCharacterMovementComponent* MovementComp = TargetCharacter->GetCharacterMovement();
    if (!MovementComp) {return;}
    const FVector TargetLocation = TargetCharacter->GetActorLocation();
    const float Distance = FVector::Dist(BlastOrigin, TargetLocation);
    // Max Distance guard
    if (MaxDistance > 0.0f && Distance > MaxDistance) {return;}
    // Direction calculation (away from BlastOrigin)
    FVector KnockbackDir = (TargetLocation - BlastOrigin).GetSafeNormal();
    if (KnockbackDir.IsNearlyZero())
    {
        KnockbackDir = FVector::UpVector; // Fallback if perfectly centered
    }
    // Falloff curve evaluation
    float FalloffMultiplier = 1.0f;
    if (FalloffCurve && MaxDistance > 0.0f)
    {
        const float NormalizedDistance = FMath::Clamp(Distance / MaxDistance, 0.0f, 1.0f);
        FalloffMultiplier = FalloffCurve->GetFloatValue(NormalizedDistance);
    }
    const float FinalForceMagnitude = BaseKnockbackForce * FalloffMultiplier;
    // Configure Constant Force Root Motion Source
    TSharedPtr<FRootMotionSource_ConstantForce> ConstantForceRMS = MakeShared<FRootMotionSource_ConstantForce>();
    ConstantForceRMS->InstanceName = FName("SeismicExplosionKnockback");
    ConstantForceRMS->AccumulateMode = ERootMotionAccumulateMode::Additive;
    ConstantForceRMS->Priority = 5;
    ConstantForceRMS->Duration = FMath::Max(ForceDuration, 0.05f); // Guard against 0-duration divide errors
    ConstantForceRMS->Force = KnockbackDir * FinalForceMagnitude;
    // Preserve trajectory momentum when RMS finishes
    ConstantForceRMS->FinishVelocityParams.Mode = ERootMotionFinishVelocityMode::MaintainLastRootMotionVelocity;
    // Ground Friction Bypass: Set movement mode to Flying during the launch
    MovementComp->SetMovementMode(MOVE_Falling);
    // Apply to Character Movement Component
    MovementComp->ApplyRootMotionSource(ConstantForceRMS);
}