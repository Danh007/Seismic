#pragma once

#include "CoreMinimal.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Utility/SeismicTypes.h"
#include "SeismicCMC.generated.h"

UCLASS()
class SEISMICCORE_API USeismicCMC : public UCharacterMovementComponent
{
    GENERATED_BODY()

// =========================================================================
// NETWORKING & SAVED MOVES
// =========================================================================
private:
    class FSavedMove_Seismic : public FSavedMove_Character
    {
        typedef FSavedMove_Character Super;

        uint8 Saved_bWantsToSprint : 1; 
        FVector Saved_PendingLaunchVelocity = FVector::ZeroVector; 

        virtual bool CanCombineWith(const FSavedMovePtr& NewMove, ACharacter* Character, float MaxDelta) const override;
        virtual void Clear() override;
        virtual uint8 GetCompressedFlags() const override;
        virtual void SetMoveFor(ACharacter* Character, float InDeltaTime, FVector const& NewAccel, FNetworkPredictionData_Client_Character& ClientData) override;
        virtual void PrepMoveFor(ACharacter* Character) override;
    };

    class FNetworkPredictionData_Client_Combatant : public FNetworkPredictionData_Client_Character
    {
    public:
        FNetworkPredictionData_Client_Combatant(const UCharacterMovementComponent& ClientMovement);
        typedef FNetworkPredictionData_Client_Character Super;

        virtual FSavedMovePtr AllocateNewMove() override;
    };

protected:
    bool Safe_bWantsToSprint : 1; 

public:
    virtual FNetworkPredictionData_Client* GetPredictionData_Client() const override;

protected:
    virtual void UpdateFromCompressedFlags(uint8 Flags) override;

// -------------------------------------------------------------------------
// SETUP & UTILITIES
// -------------------------------------------------------------------------
public:
    USeismicCMC(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

    // Input API
    UFUNCTION(BlueprintCallable) void SprintPressed();
    UFUNCTION(BlueprintCallable) void SprintReleased();

    // Root Motion Utility Helper
    bool HasActiveRootMotion() const;

// -------------------------------------------------------------------------
// MOVEMENT HOOKS
// -------------------------------------------------------------------------
protected:
    virtual void CalcVelocity(float DeltaTime, float Friction, bool bFluid, float BrakingDeceleration) override;
    virtual void ApplyVelocityBraking(float DeltaTime, float Friction, float BrakingDeceleration) override;
    virtual FVector GetAirControl(float DeltaTime, float TickAirControl, const FVector& FallAcceleration) override;

public:
// -------------------------------------------------------------------------
// AIR CONTROL CONFIGURATION
// -------------------------------------------------------------------------
    // Speed-based dynamic range settings for air control.
    UPROPERTY(EditDefaultsOnly, Category = "Seismic Movement|Air Control")
    FSpeedCurveRange AirControlSettings;
    /** 
     * Controls how much mid-air velocity vector is rotated into turns instead of dragging momentum.
     * 0.0 = Standard Unreal physics (heavy drag / momentum drift).
     * 0.2 - 0.4 = Fluid, responsive turning (cuts turn drag while preserving jump momentum).
     * 1.0 = Arcade-like instant vector redirection.
     */
    UPROPERTY(EditDefaultsOnly, Category = "Seismic Movement|Air Control", meta = (ClampMin = "0.0", ClampMax = "1.0"))
    float AirControl_TurnRedirection = 0.25f;

// -------------------------------------------------------------------------
// CONFIGURATION
// -------------------------------------------------------------------------
    /** Baseline walking speed (cm/s). */
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Seismic Movement|Speed")
    float Walk_TargetSpeed = 300.0f;

    /** Target speed while sprinting (cm/s). */
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Seismic Movement|Speed")
    float Sprint_TargetSpeed = 900.0f;

    /** Target speed while crouching (cm/s). */
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Seismic Movement|Speed")
    float Crouch_TargetSpeed = 200.0f;

    /** Returns instantaneous target speed based on active movement state flags. */
    virtual float GetSeismicTargetSpeed() const;

    /** Dynamic acceleration rate based on speed ratio (Ratio range: 0.0 -> 1.0). */
    UPROPERTY(EditDefaultsOnly, Category = "Seismic Movement|Sprint")
    FSpeedCurveRange Sprint_AccelerationSettings;

    /** Dynamic decay rate for explosion/launch landings (Ratio range: 1.0 -> 2.0+). */
    UPROPERTY(EditDefaultsOnly, Category = "Seismic Movement|Sprint")
    FSpeedCurveRange Sprint_OverSpeedDecaySettings;

    /** Dynamic steering responsiveness across all sprint speeds (Ratio range: 0.0 -> 2.0+). */
    UPROPERTY(EditDefaultsOnly, Category = "Seismic Movement|Sprint")
    FSpeedCurveRange Sprint_SteeringSettings;

    /** Dynamic braking deceleration when input opposes current movement direction. 
     *  Input range maps alignment Dot Product (-1.0 = Direct Backwards, 0.0 = Perpendicular).
     */
    UPROPERTY(EditDefaultsOnly, Category = "Seismic Movement|Sprint")
    FSpeedCurveRange Sprint_OpposingInputBrakingSettings;

    /** Dynamic steering multiplier based on velocity-to-input alignment dot product.
     *  Input range maps Dot Product (-1.0 = Pure Reversal, 1.0 = Direct Forward).
     */
    UPROPERTY(EditDefaultsOnly, Category = "Seismic Movement|Sprint")
    FSpeedCurveRange Sprint_OpposingSteeringSettings;
// -------------------------------------------------------------------------
// DEBUG
// -------------------------------------------------------------------------
    /** Enables live on-screen telemetry for custom sprint curves and speed state. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Seismic Movement|Debug")
    bool bShowSprintDebug = true;

// -------------------------------------------------------------------------
// HELPERS
// -------------------------------------------------------------------------
    /** Returns the exact calculated air control scalar active for the current frame. */
    UFUNCTION(BlueprintPure, Category = "Seismic Movement|Air Control") float GetCurrentAirControl() const {return CalculateDynamicAirControl();}
    /** Returns the live evaluated max acceleration taking speed/curves into account. */
    UFUNCTION(BlueprintPure, Category = "Seismic Movement|Ground") float GetCurrentMaxAcceleration() const { return GetMaxAcceleration(); }
    /** Dynamic scalar calculation helper */
    float CalculateDynamicAirControl() const;
};