#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "Curves/CurveFloat.h"
#include "GameFramework/RootMotionSource.h"
#include "SeismicBFL.generated.h"

UCLASS()
class SEISMICCORE_API USeismicBFL : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintPure, Category = "Seismic|Math", meta = (DisplayName = "Evaluate Blast Feel"))
	static float EvaluateBlastFeel(float Value, float MaxRange, float LerpA, const FRuntimeFloatCurve& Curve);

	UFUNCTION(BlueprintPure, Category = "Seismic|Movement", meta = (DefaultToSelf = "Ability"))
	static USeismicCMC* GetSeismicCMC(const UGameplayAbility* Ability);

	/**
     * Smoothly rotates a 3D velocity vector's 2D horizontal heading toward a target direction without losing speed.
     * Uses true exponential decay for frame-rate and network-prediction determinism.
     *
     * @param CurrentVelocity Current 3D velocity vector.
     * @param TargetDirection Target heading direction (e.g., input or acceleration vector).
     * @param InterpSpeed Instantaneous steering interpolation rate (k).
     * @param DeltaTime Frame delta time.
     * @return New 3D velocity vector with redirected 2D heading and intact horizontal speed.
     */
    UFUNCTION(BlueprintPure, Category = "Seismic|Movement|Math")
    static FVector RedirectVelocity2D(
        const FVector& CurrentVelocity,
        const FVector& TargetDirection,
        float InterpSpeed,
        float DeltaTime);
    /**
     * Applies a network-safe directional knockback using a Constant Force Root Motion Source.
     */
    UFUNCTION(BlueprintCallable, Category = "Seismic|Movement|Knockback")
    static void ApplySeismicKnockback(
        ACharacter* TargetCharacter,
        FVector BlastOrigin,
        float BaseKnockbackForce,
        UCurveFloat* FalloffCurve,
        float MaxDistance,
        float ForceDuration = 0.2f);
};