#pragma once

#include "CoreMinimal.h"
#include "Curves/CurveFloat.h"
#include "Engine/HitResult.h"
#include "SeismicTypes.generated.h" // Replace with your file's generated header name

/** 
 * Generic container for dynamic float mapping based on an input range and optional curve.
 */
USTRUCT(BlueprintType)
struct SEISMICCORE_API FSpeedCurveRange
{
    GENERATED_BODY()

    /** Enables dynamic range calculation based on input value. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Curve Mapping")
    bool bEnableDynamic = false;
    /** Base or constant value when dynamic calculation is disabled, or at maximum speed input. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Curve Mapping")
    float ValueMin = 0.15f;
    /** Target value at minimum speed input. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Curve Mapping", meta = (EditCondition = "bEnableDynamic"))
    float ValueMax = 0.8f;
    /** Input threshold at which ValueMax is applied. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Curve Mapping", meta = (EditCondition = "bEnableDynamic"))
    float InputMin = 0.0f;
    /** Input threshold at which ValueMin is reached. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Curve Mapping", meta = (EditCondition = "bEnableDynamic"))
    float InputMax = 1200.0f;
    /** Optional curve driving non-linear mapping between InputMin and InputMax. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Curve Mapping", meta = (EditCondition = "bEnableDynamic"))
    TObjectPtr<UCurveFloat> Curve = nullptr;
    /** 
     * Evaluates the input value against the range thresholds and curve.
     * Returns ValueMin if dynamic calculation is disabled or input thresholds match.
     */
    float Evaluate(float RawInput) const
    {
        if (!bEnableDynamic)
        {
            return ValueMin;
        }
        if (FMath::IsNearlyEqual(InputMin, InputMax))
        {
            return ValueMin;
        }
        // Map input into 0.0 -> 1.0 alpha range
        const float InputAlpha = FMath::GetMappedRangeValueClamped(
            FVector2D(InputMin, InputMax),
            FVector2D(0.0f, 1.0f),
            RawInput
        );
        // Sample curve (falls back to linear if curve asset is unassigned)
        const float CurveAlpha = Curve ? Curve->GetFloatValue(InputAlpha) : InputAlpha;
        // Lerp between Min and Max output values
        return FMath::Lerp(ValueMin, ValueMax, CurveAlpha);
    }
    /** 
     * Evaluates dynamic value using a normalized ratio (CurrentValue / TargetValue).
     * Safely guards against division by zero.
     */
    float EvaluateRatio(float CurrentValue, float TargetValue) const
    {
        if (FMath::IsNearlyZero(TargetValue))
        {
            return ValueMin;
        }
        
        return Evaluate(CurrentValue / TargetValue);
    }
};

USTRUCT(BlueprintType)
struct FSeismicImpactData
{
    GENERATED_BODY()

    /** Epicenter of the explosion in world space */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Impact")
    FVector Origin = FVector::ZeroVector;

    /** Knockback force magnitude */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Impact")
    float Force = 1000.0f;

    /** Explosion radius */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Impact")
    float Radius = 500.0f;

    /** Duration of the root motion force (for characters) */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Impact")
    float Duration = 0.3f;

    /** The actual trace hit result from the explosion query */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Impact")
    FHitResult HitResult;
};

UCLASS(BlueprintType)
class SEISMICCORE_API USeismicImpactPayload : public UObject
{
    GENERATED_BODY()

public:
    UPROPERTY(BlueprintReadOnly, Category = "Impact")
    FSeismicImpactData ImpactData;
};