#include "GAS/Cue/GC_Knockback.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/RootMotionSource.h"

UGC_Knockback::UGC_Knockback()
{
	GameplayCueTag = FGameplayTag::RequestGameplayTag(FName("GameplayCue.Knockback"));
}

bool UGC_Knockback::OnExecute_Implementation(AActor* Target, const FGameplayCueParameters& Parameters) const
{
	ACharacter* TargetCharacter = Cast<ACharacter>(Target);
	if (!TargetCharacter || !TargetCharacter->GetCharacterMovement())
	{
		return false;
	}

	const FHitResult* HitResult = Parameters.EffectContext.GetHitResult();
	if (!HitResult || HitResult->TraceStart.IsZero())
	{
		return false;
	}

	UCharacterMovementComponent* CMC = TargetCharacter->GetCharacterMovement();

	// 1. Get Force Magnitude passed from Gameplay Effect Context
	float KnockbackForce = Parameters.RawMagnitude > 0.0f ? Parameters.RawMagnitude : 1000.0f;

	// 2. Compute pure blast vector from origin to target
	const FVector BlastOrigin = HitResult->TraceStart;
	const FVector TargetLoc = TargetCharacter->GetActorLocation();

	FVector BlastDirection = BlastOrigin.Equals(TargetLoc, 1.0f)
		? TargetCharacter->GetActorUpVector()
		: (TargetLoc - BlastOrigin).GetSafeNormal();

	// 3. Ensure minimum Z lift angle so ground friction doesn't eat horizontal force
	if (BlastDirection.Z < 0.3f)
	{
		BlastDirection.Z = 0.3f;
		BlastDirection.Normalize();
	}

	// 4. Set falling mode and apply pure Additive Root Motion Source
	CMC->SetMovementMode(EMovementMode::MOVE_Falling);

	TSharedPtr<FRootMotionSource_ConstantForce> RMS = MakeShared<FRootMotionSource_ConstantForce>();
	RMS->InstanceName = FName("SeismicKnockbackImpulse");
	RMS->AccumulateMode = ERootMotionAccumulateMode::Additive;
	RMS->Priority = 10;
	RMS->Force = BlastDirection * KnockbackForce;
	RMS->Duration = 0.12f;
	RMS->FinishVelocityParams.Mode = ERootMotionFinishVelocityMode::MaintainLastRootMotionVelocity;

	CMC->ApplyRootMotionSource(RMS);
	UE_LOG(LogTemp, Warning, TEXT("[GC_Knockback] IsServer: %d | Target: %s | TraceStart: %s | Origin: %s"),
	TargetCharacter->HasAuthority() ? 1 : 0,
	*TargetCharacter->GetName(),
	*HitResult->TraceStart.ToString(),
	*Parameters.EffectContext.GetOrigin().ToString());
	return true;
}