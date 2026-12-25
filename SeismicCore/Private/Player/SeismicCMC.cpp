#include "Player/SeismicCMC.h"
#include "Utility/SeismicBFL.h"
#include "GameFramework/Character.h"

// -------------------------------------------------------------------------
// INITIALIZATION
// -------------------------------------------------------------------------
USeismicCMC::USeismicCMC(const FObjectInitializer& ObjectInitializer)
    : Super(ObjectInitializer)
{
    Safe_bWantsToSprint = false;

    NavAgentProps.bCanCrouch = true;

    Sprint_TargetSpeed = 900.0f;

    // Acceleration Profile
    Sprint_AccelerationSettings.bEnableDynamic = true;
    Sprint_AccelerationSettings.InputMin = 0.0f;
    Sprint_AccelerationSettings.InputMax = 1.0f;
    Sprint_AccelerationSettings.ValueMin = 4000.0f;
    Sprint_AccelerationSettings.ValueMax = 0.0f;


    // Over-Speed Decay Profile
    Sprint_OverSpeedDecaySettings.bEnableDynamic = true;
    Sprint_OverSpeedDecaySettings.InputMin = 1.0f;
    Sprint_OverSpeedDecaySettings.InputMax = 2.0f;
    Sprint_OverSpeedDecaySettings.ValueMin = 300.0f;
    Sprint_OverSpeedDecaySettings.ValueMax = 1800.0f;

    // Steering Profile
    Sprint_SteeringSettings.bEnableDynamic = true;
    Sprint_SteeringSettings.InputMin = 0.0f;
    Sprint_SteeringSettings.InputMax = 1.5f;
    Sprint_SteeringSettings.ValueMax = 10.0f;
    Sprint_SteeringSettings.ValueMin = 1.0f;

    // Opposing Input Braking Profile (Alignment Dot Product: -1.0 to 0.0)
    Sprint_OpposingInputBrakingSettings.bEnableDynamic = true;
    Sprint_OpposingInputBrakingSettings.InputMin = -1.0f;  // Direct 180° turnaround (Dot = -1.0)
    Sprint_OpposingInputBrakingSettings.InputMax = 0.0f;   // 90° Perpendicular turn (Dot = 0.0)
    Sprint_OpposingInputBrakingSettings.ValueMin = 5000.0f; // Max braking force at -1.0 (near-instant stop)
    Sprint_OpposingInputBrakingSettings.ValueMax = 2000.0f; // Moderate braking force near 0.0 (smooth pivot)

    // Opposing Steering Multiplier Profile (Input: Alignment Dot Product -1.0 to 1.0)
    Sprint_OpposingSteeringSettings.bEnableDynamic = true;
    Sprint_OpposingSteeringSettings.InputMin = -1.0f; // Pure 180° reversal (Dot = -1.0)
    Sprint_OpposingSteeringSettings.InputMax = 1.0f;  // Direct forward alignment (Dot = 1.0)
    Sprint_OpposingSteeringSettings.ValueMin = 3.0f;  // 3.0x steering multiplier at -1.0 (whip turn)
    Sprint_OpposingSteeringSettings.ValueMax = 1.0f;  // 1.0x baseline multiplier at 1.0 (normal steerin

    NetworkSmoothingMode = ENetworkSmoothingMode::Exponential;
    NetworkLargeClientCorrectionDistance = 45.0f;
}

// -------------------------------------------------------------------------
// ROOT MOTION HELPERS
// -------------------------------------------------------------------------
bool USeismicCMC::HasActiveRootMotion() const
{
    return HasAnimRootMotion() || CurrentRootMotion.HasActiveRootMotionSources();
}

// -------------------------------------------------------------------------
// SAVED MOVE IMPLEMENTATION
// -------------------------------------------------------------------------
bool USeismicCMC::FSavedMove_Seismic::CanCombineWith(const FSavedMovePtr& NewMove, ACharacter* Character, float MaxDelta) const
{
    FSavedMove_Seismic* NewCombatantMove = static_cast<FSavedMove_Seismic*>(NewMove.Get());

    if (!Saved_PendingLaunchVelocity.IsZero() || !NewCombatantMove->Saved_PendingLaunchVelocity.IsZero())
    {
        return false;
    }
    if (Saved_bWantsToSprint != NewCombatantMove->Saved_bWantsToSprint)
    {
        return false;
    }
    return FSavedMove_Character::CanCombineWith(NewMove, Character, MaxDelta);
}

void USeismicCMC::FSavedMove_Seismic::Clear()
{
    FSavedMove_Character::Clear();

    Saved_bWantsToSprint = 0;
    Saved_PendingLaunchVelocity = FVector::ZeroVector;
}

uint8 USeismicCMC::FSavedMove_Seismic::GetCompressedFlags() const
{
    uint8 Result = Super::GetCompressedFlags();
    if (Saved_bWantsToSprint) Result |= FLAG_Custom_0;
    return Result;
}

void USeismicCMC::FSavedMove_Seismic::SetMoveFor(ACharacter* Character, float InDeltaTime, FVector const& NewAccel, FNetworkPredictionData_Client_Character& ClientData)
{
    FSavedMove_Character::SetMoveFor(Character, InDeltaTime, NewAccel, ClientData);
    USeismicCMC* MovementComponent = Cast<USeismicCMC>(Character->GetCharacterMovement());

    Saved_bWantsToSprint = MovementComponent->Safe_bWantsToSprint; 
    Saved_PendingLaunchVelocity = MovementComponent->PendingLaunchVelocity;
}

void USeismicCMC::FSavedMove_Seismic::PrepMoveFor(ACharacter* Character)
{
    FSavedMove_Character::PrepMoveFor(Character);
    USeismicCMC* MovementComponent = Cast<USeismicCMC>(Character->GetCharacterMovement());

    MovementComponent->Safe_bWantsToSprint = Saved_bWantsToSprint;
    MovementComponent->PendingLaunchVelocity = Saved_PendingLaunchVelocity;
}

// -------------------------------------------------------------------------
// NETWORK PREDICTION DATA CLIENT IMPLEMENTATION
// -------------------------------------------------------------------------
USeismicCMC::FNetworkPredictionData_Client_Combatant::FNetworkPredictionData_Client_Combatant(const UCharacterMovementComponent& ClientMovement) 
    : Super(ClientMovement) {}

FSavedMovePtr USeismicCMC::FNetworkPredictionData_Client_Combatant::AllocateNewMove()
{
    return FSavedMovePtr(new FSavedMove_Seismic); 
}

FNetworkPredictionData_Client* USeismicCMC::GetPredictionData_Client() const
{
    check(PawnOwner != nullptr);
    
    if (ClientPredictionData == nullptr)
    {
        USeismicCMC* MutableThis = const_cast<USeismicCMC*>(this);
        MutableThis->ClientPredictionData = new FNetworkPredictionData_Client_Combatant(*this);
        MutableThis->ClientPredictionData->MaxSmoothNetUpdateDist = 92.f;
        MutableThis->ClientPredictionData->NoSmoothNetUpdateDist = 140.f;
    }
    return ClientPredictionData;
}

void USeismicCMC::UpdateFromCompressedFlags(uint8 Flags)
{
    Super::UpdateFromCompressedFlags(Flags);
    Safe_bWantsToSprint = (Flags & FSavedMove_Seismic::FLAG_Custom_0) != 0;
}

// -------------------------------------------------------------------------
// MOVEMENT LOGIC
// -------------------------------------------------------------------------

void USeismicCMC::CalcVelocity(float DeltaTime, float Friction, bool bFluid, float BrakingDeceleration)
{
    // -------------------------------------------------------------------------
    // CUSTOM SPRINT ARCHITECTURE
    // -------------------------------------------------------------------------
    if (IsWalking())
    {
        // Releasing movement keys delegates cleanly to standard braking friction
        if (Acceleration.IsNearlyZero())
        {
            ApplyVelocityBraking(DeltaTime, Friction, BrakingDeceleration);
            return;
        }

        const float TargetSpeed = GetSeismicTargetSpeed();
        const FVector TargetInputDir2D = Acceleration.GetSafeNormal2D();
        const FVector Vel2D = FVector(Velocity.X, Velocity.Y, 0.0f);
        const float CurrentSpeed2D = Vel2D.Size();

        // CONTINUOUS ADDITIVE OPPOSING BRAKING / RESISTANCE
        float OpposingBrakingRate = 0.0f;
        float SpeedAfterBraking = CurrentSpeed2D;
        float InputAlignment = 1.0f;

        if (CurrentSpeed2D > KINDA_SMALL_NUMBER)
        {
            const FVector VelDir2D = Vel2D / CurrentSpeed2D;
            InputAlignment = FVector::DotProduct(VelDir2D, TargetInputDir2D);

            // Sample resistance rate based on alignment (Dot: -1.0 to 1.0)
            OpposingBrakingRate = Sprint_OpposingInputBrakingSettings.Evaluate(InputAlignment);

            // Apply opposing resistance additively to current speed magnitude
            SpeedAfterBraking = FMath::Max(0.0f, CurrentSpeed2D - (OpposingBrakingRate * DeltaTime));
        }

        // Dynamic Rate Selection (Under-Speed vs. Over-Speed / Sprint-to-Walk Bleed)
        const bool bIsOverSpeed = (SpeedAfterBraking > TargetSpeed);
        const float DynamicInterpRate = bIsOverSpeed 
            ? Sprint_OverSpeedDecaySettings.EvaluateRatio(SpeedAfterBraking, TargetSpeed)
            : Sprint_AccelerationSettings.EvaluateRatio(SpeedAfterBraking, TargetSpeed);

        // Interpolate Speed toward Active TargetSpeed
        const float NewSpeed2D = FMath::FInterpConstantTo(SpeedAfterBraking, TargetSpeed, DeltaTime, DynamicInterpRate);

        // DIRECTIONAL STEERING & DYNAMIC ALIGNMENT MULTIPLIER
        float DynamicSteeringRate = 0.0f;
        float SteeringMultiplier = 1.0f;
        FVector NewDir2D = TargetInputDir2D;

        if (CurrentSpeed2D > KINDA_SMALL_NUMBER)
        {
            // Base steering rate evaluated from speed ratio curve
            const float BaseSteeringRate = Sprint_SteeringSettings.EvaluateRatio(CurrentSpeed2D, TargetSpeed);

            // Alignment multiplier evaluated dynamically from dot product alignment
            SteeringMultiplier = Sprint_OpposingSteeringSettings.Evaluate(InputAlignment);

            // Final effective steering rate
            DynamicSteeringRate = BaseSteeringRate * SteeringMultiplier;

            NewDir2D = USeismicBFL::RedirectVelocity2D(
                Velocity,
                TargetInputDir2D,
                DynamicSteeringRate,
                DeltaTime
            ).GetSafeNormal2D(KINDA_SMALL_NUMBER, TargetInputDir2D);
        }

        // Apply Final Velocity
        Velocity.X = NewDir2D.X * NewSpeed2D;
        Velocity.Y = NewDir2D.Y * NewSpeed2D;

        // Live Telemetry
#if !UE_BUILD_SHIPPING
        if (bShowSprintDebug && GEngine)
        {
            const float SpeedRatio = (TargetSpeed > 0.0f) ? (NewSpeed2D / TargetSpeed) : 0.0f;
            const FString ModeStr = bIsOverSpeed ? TEXT("OVER-SPEED DECAY") : TEXT("ACCELERATING");
            const FColor HUDColor = bIsOverSpeed ? FColor::Orange : FColor::Green;

            FString DebugMsg = FString::Printf(
                TEXT("[SEISMIC GROUND TELEMETRY]\n")
                TEXT("  Mode:           %s\n")
                TEXT("  Speed (2D):     %.1f / %.1f cm/s\n")
                TEXT("  Input Alignment:%.2f\n")
                TEXT("  Opposing Brake: %.1f cm/s²\n")
                TEXT("  Interp Rate:    %.1f cm/s²\n")
                TEXT("  Steering Rate:  %.2f (x%.2f)"),
                *ModeStr,
                NewSpeed2D,
                TargetSpeed,
                InputAlignment,
                OpposingBrakingRate,
                DynamicInterpRate,
                DynamicSteeringRate,
                SteeringMultiplier
            );

            GEngine->AddOnScreenDebugMessage(100, 0.0f, HUDColor, DebugMsg);
        }
#endif

        return; // Complete engine bypass for all ground movement
    }

    // -------------------------------------------------------------------------
    // DEFAULT ENGINE PATH (Walking, Crouching, Falling, etc.)
    // -------------------------------------------------------------------------
    Super::CalcVelocity(DeltaTime, Friction, bFluid, BrakingDeceleration);
    
    if (IsFalling() && AirControl_TurnRedirection > 0.0f && !Acceleration.IsNearlyZero())
    {
        // Evaluate rate dynamically for this frame's velocity state
        const float ActiveAirControl = GetCurrentAirControl();
        const float DynamicSteeringRate = AirControl_TurnRedirection * ActiveAirControl * 15.0f;

        // Pass instantaneous rate to frame-rate independent decay math
        Velocity = USeismicBFL::RedirectVelocity2D(
            Velocity,
            Acceleration,
            DynamicSteeringRate,
            DeltaTime
        );
    }
}

void USeismicCMC::ApplyVelocityBraking(float DeltaTime, float Friction, float BrakingDeceleration)
{
    // Bypass friction/braking while GAS / Montage Root Motion is active
    if (HasActiveRootMotion())
    {
        Super::ApplyVelocityBraking(DeltaTime, 0.0f, 0.0f);
        return;
    }

    Super::ApplyVelocityBraking(DeltaTime, Friction, BrakingDeceleration);
}

FVector USeismicCMC::GetAirControl(float DeltaTime, float TickAirControl, const FVector& FallAcceleration)
{
    // Compute our dynamic scalar
    const float DynamicAirControl = CalculateDynamicAirControl();

    // Pass the dynamic scalar into the engine's built-in vector calculation
    return Super::GetAirControl(DeltaTime, DynamicAirControl, FallAcceleration);
}

// -------------------------------------------------------------------------
// HELPERS
// -------------------------------------------------------------------------
float USeismicCMC::CalculateDynamicAirControl() const
{
    // Pass current 2D speed straight into the struct's evaluator
    const float Speed2D = Velocity.Size2D();
    return AirControlSettings.Evaluate(Speed2D);
}

float USeismicCMC::GetSeismicTargetSpeed() const
{
    if (IsCrouching())
    {
        return Crouch_TargetSpeed;
    }

    if (Safe_bWantsToSprint)
    {
        return Sprint_TargetSpeed;
    }

    return Walk_TargetSpeed;
}

// -------------------------------------------------------------------------
// INPUT APIS
// -------------------------------------------------------------------------
void USeismicCMC::SprintPressed()
{
    Safe_bWantsToSprint = true;
}

void USeismicCMC::SprintReleased()
{
    Safe_bWantsToSprint = false;
}

