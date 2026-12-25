# Seismic

A custom Unreal Engine C++ project exploring **networked character movement**, client-side prediction, and Gameplay Ability System (GAS) integration.

## Technical Highlights

- **Custom Networked Movement (`USeismicCMC`):** Extended `UCharacterMovementComponent` with a custom `FSavedMove_Character` and `FNetworkPredictionData_Client_Character` pipeline for deterministic client-side prediction, server reconciliation, and move-combination guards for custom sprint and launch-velocity states.
- **Bandwidth & State Synchronization:** Packed custom movement state into compressed network flags (`FLAG_Custom_0`) and tuned exponential smoothing and correction thresholds (`NetworkLargeClientCorrectionDistance`, `MaxSmoothNetUpdateDist`) for responsive multiplayer motion under latency.
- **Parametric Physics & Steering:** Overrode `CalcVelocity`, `ApplyVelocityBraking`, and `GetAirControl` with curve-driven acceleration, over-speed decay, and dot-product-aligned braking/steering multipliers—plus frame-rate-independent 2D air-control redirection—while bypassing ground braking during active GAS/montage root motion.
- **Debugging & Observability:** Built compile-gated (`!UE_BUILD_SHIPPING`) on-screen telemetry showing instantaneous speed ratios, alignment dot products, braking/interpolation rates, and steering multipliers for real-time profiling.

## Key Files

- [`SeismicCMC.h`](Source/SeismicCore/Public/Player/SeismicCMC.h) — Saved move definitions, prediction data setup, and tunable movement curve structs.
- [`SeismicCMC.cpp`](Source/SeismicCore/Private/Player/SeismicCMC.cpp) — Compressed flag handling, custom velocity/braking overrides, air-control redirection, and live telemetry.

## Tech Stack

- Unreal Engine (C++), Gameplay Ability System (GAS)
- Custom Shaders & Material Layering System
