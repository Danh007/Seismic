# Goal
To explore/extend the networking capabilities of UnrealEngine GAS(Gameplay Ability System) to support physics based movement.
The end result is a reusable module that can put into any unreal project and give it an extensive set of networked movement abilities that can be used for any character in the game.

# SeismicCMC
- Custom Networked Movement (USeismicCMC): Extended Unreal's UCharacterMovementComponent with a custom FSavedMove_Character and FNetworkPredictionData_Client_Character pipeline to support deterministic client-side prediction, server reconciliation, and move-combination guards for custom sprint and launch-velocity states.   
- Bandwidth & State Synchronization: Packed custom movement state into Unreal's compressed network flags (FLAG_Custom_0) and tuned exponential network smoothing and correction thresholds (NetworkLargeClientCorrectionDistance, MaxSmoothNetUpdateDist) to keep multiplayer motion responsive under latency.
- Parametric Physics & Steering Engine: Overrode CalcVelocity, ApplyVelocityBraking, and GetAirControl with curve-driven acceleration, over-speed decay, and dot-product-aligned braking/steering multipliers—plus frame-rate-independent 2D air-control redirection—while cleanly bypassing ground braking during active GAS/montage root motion.   
- Debugging & Observability: Built live, compile-gated (!UE_BUILD_SHIPPING) on-screen telemetry displaying instantaneous speed ratios, alignment dot products, braking/interpolation rates, and steering multipliers to profile and tune movement feel in real time.   
