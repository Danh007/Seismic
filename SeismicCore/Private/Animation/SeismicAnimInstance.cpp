#include "Animation/SeismicAnimInstance.h"
#include "Character/SeismicCharacter.h"
#include "Player/SeismicCMC.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"
#include "Kismet/KismetMathLibrary.h"
#include "KismetAnimationLibrary.h"

USeismicAnimInstance::USeismicAnimInstance(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	bASCInitialized = false;
}

void USeismicAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();

	// Cache character and movement component pointers
	if (AActor* OwningActor = GetOwningActor())
	{
		if (ASeismicCharacter* Character = Cast<ASeismicCharacter>(OwningActor))
		{
			CachedCharacter = Character;
			CachedCMC = Character->GetSeismicCMC();
		}
	}

	// Attempt initial ASC caching
	TryInitializeASC();
}

void USeismicAnimInstance::NativeBeginPlay()
{
	Super::NativeBeginPlay();

	// Secondary attempt to bind ASC on BeginPlay if initialization occurred late
	if (!bASCInitialized)
	{
		TryInitializeASC();
	}
}

bool USeismicAnimInstance::TryInitializeASC()
{
	if (bASCInitialized)
	{
		return true;
	}

	AActor* OwningActor = GetOwningActor();
	if (!OwningActor)
	{
		return false;
	}

	// Engine-native helper automatically checks IAbilitySystemInterface on Character or PlayerState
	UAbilitySystemComponent* ResolvedASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(OwningActor);
	if (ResolvedASC)
	{
		CachedASC = ResolvedASC;
		bASCInitialized = true;

		// Virtual hook for child classes / tag setup
		OnAbilitySystemComponentInitialized(ResolvedASC);
		return true;
	}

	return false;
}

void USeismicAnimInstance::OnAbilitySystemComponentInitialized(UAbilitySystemComponent* ASC)
{
	if (!ASC)
	{
		return;
	}

	// 1. Initial snapshot of all currently active tags on the ASC
	ASC->GetOwnedGameplayTags(ActiveGameplayTags);

	// 2. Subscribe to generic tag change events (Fires whenever ANY tag count changes)
	GenericTagDelegateHandle = ASC->RegisterGenericGameplayTagEvent().AddUObject(this, &USeismicAnimInstance::OnGameplayTagChanged);
}

void USeismicAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	// Fallback check: keep trying to find the ASC if player state replication was delayed
	if (!bASCInitialized)
	{
		TryInitializeASC();
	}
}

void USeismicAnimInstance::NativeThreadSafeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeThreadSafeUpdateAnimation(DeltaSeconds);
	// Ensure cached pointers are valid before processing kinematics
	if (!CachedCharacter.IsValid() || !CachedCMC.IsValid())
	{
		return;
	}
	// Extract shared movement data needed across all mesh roles
	UpdateLocomotionData(DeltaSeconds);
	// Dispatch role-specific math based on configured MeshRole
	UpdateRoleSpecificData(DeltaSeconds);
}

void USeismicAnimInstance::NativeUninitializeAnimation()
{
	// Clean up ASC delegate subscriptions to prevent memory leaks or calling dead AnimInstances
	if (CachedASC.IsValid() && GenericTagDelegateHandle.IsValid())
	{
		CachedASC->RegisterGenericGameplayTagEvent().Remove(GenericTagDelegateHandle);
		GenericTagDelegateHandle.Reset();
	}

	ActiveGameplayTags.Reset();
	bASCInitialized = false;

	Super::NativeUninitializeAnimation();
}

void USeismicAnimInstance::OnGameplayTagChanged(const FGameplayTag Tag, int32 NewCount)
{
	if (NewCount > 0)
	{
		ActiveGameplayTags.AddTag(Tag);
	}
	else
	{
		ActiveGameplayTags.RemoveTag(Tag);
	}
}

bool USeismicAnimInstance::HasMatchingGameplayTag(FGameplayTag TagToCheck) const
{
	return ActiveGameplayTags.HasTagExact(TagToCheck);
}

bool USeismicAnimInstance::HasAllMatchingGameplayTags(const FGameplayTagContainer& TagContainer) const
{
	return ActiveGameplayTags.HasAllExact(TagContainer);
}

void USeismicAnimInstance::UpdateLocomotionData(float DeltaSeconds)
{
    const ASeismicCharacter* Character = CachedCharacter.Get();
    const USeismicCMC* CMC = CachedCMC.Get();

    // Guard check to prevent crashes if references aren't initialized yet
    if (!Character || !CMC)
    {
        return;
    }

    // Kinematic vectors
    WorldVelocity = Character->GetVelocity();
    WorldAcceleration = CMC->GetCurrentAcceleration();

    // Speeds and flags
    GroundSpeed = WorldVelocity.Size2D();
    bIsMoving = GroundSpeed > 3.0f;
    bHasAcceleration = WorldAcceleration.SizeSquared2D() > 1.0f;

    // CMC Mode States
    bIsFalling = CMC->IsFalling();
    bIsCrouching = CMC->IsCrouching();

    // Rotations & Delta Calculation
    ActorRotation = Character->GetActorRotation();
    ControlRotation = Character->GetControlRotation(); // Alternatively: Character->GetBaseAimRotation()
    ControlActorDeltaRotation = UKismetMathLibrary::NormalizedDeltaRotator(ControlRotation, ActorRotation);

    // Orientation math (Strafe Angle / Locomotion Direction)
    LocomotionDirection = UKismetAnimationLibrary::CalculateDirection(WorldVelocity, ActorRotation);

    // Camera / Aim Pitch Angle (-90 to +90)
    PitchAngle = UKismetMathLibrary::NormalizeAxis(ControlRotation.Pitch);
}

void USeismicAnimInstance::UpdateRoleSpecificData(float DeltaSeconds)
{
	switch (MeshRole)
	{
	case ESeismicMeshRole::FirstPerson_Arms:
		UpdateFirstPersonSway(DeltaSeconds);
		break;

	case ESeismicMeshRole::FirstPerson_Torso:
		// Left intentionally lightweight - static pitch/offset handled directly in ABP
		break;

	case ESeismicMeshRole::Shadow_Parkour:
	case ESeismicMeshRole::AI_FullBody:
		// Full-body specific updates (e.g. foot IK or parkour state tracking)
		break;
	}
}

void USeismicAnimInstance::UpdateFirstPersonSway(float DeltaSeconds)
{
	if (DeltaSeconds <= 0.0f || !CachedCharacter.IsValid())
	{
		return;
	}

	const ASeismicCharacter* Character = CachedCharacter.Get();
	const FRotator CurrentAimRotation = Character->GetBaseAimRotation();

	// Calculate raw rotation rate (delta pitch and yaw)
	const FRotator DeltaAimRotation = (CurrentAimRotation - PreviousAimRotation).GetNormalized();
	PreviousAimRotation = CurrentAimRotation;

	// Target angular sway (Invert values so arms lag behind camera movement)
	const float TargetSwayYaw = FMath::Clamp(-DeltaAimRotation.Yaw * SwayRotationMultiplier, -MaxSwayAngle, MaxSwayAngle);
	const float TargetSwayPitch = FMath::Clamp(DeltaAimRotation.Pitch * SwayRotationMultiplier, -MaxSwayAngle, MaxSwayAngle);

	const FRotator TargetSwayRotator(TargetSwayPitch, TargetSwayYaw, 0.0f);

	// Smooth angular sway interpolation
	SwayRotationOffset = FMath::RInterpTo(SwayRotationOffset, TargetSwayRotator, DeltaSeconds, SwayInterpSpeed);

	// Target translational lag (Vertical Z lag when falling/jumping, Y lag when strafing)
	const float TargetLocationZ = FMath::Clamp(-WorldVelocity.Z * 0.01f, -5.0f, 5.0f);
	const float TargetLocationY = FMath::Clamp(LocomotionDirection * 0.02f, -3.0f, 3.0f);

	const FVector TargetLocationVector(0.0f, TargetLocationY, TargetLocationZ);

	// Smooth location lag interpolation
	SwayLocationOffset = FMath::VInterpTo(SwayLocationOffset, TargetLocationVector, DeltaSeconds, SwayInterpSpeed);
}

void USeismicAnimInstance::LinkAnimLayer(TSubclassOf<UAnimInstance> LayerClass)
{
	if (!LayerClass)
	{
		return;
	}

	// Native Engine call: links the specified layer class to any matching Anim Layer Interface nodes in the AnimGraph
	LinkAnimClassLayers(LayerClass);
}

void USeismicAnimInstance::UnlinkAnimLayer(TSubclassOf<UAnimInstance> LayerClass)
{
	if (!LayerClass)
	{
		return;
	}

	// Native Engine call: safely unlinks the layer class
	UnlinkAnimClassLayers(LayerClass);
}

bool USeismicAnimInstance::IsAnimLayerLinked(TSubclassOf<UAnimInstance> LayerClass) const
{
	if (!LayerClass)
	{
		return false;
	}

	// Queries native linked layer array for an instance matching the class
	return GetLinkedAnimLayerInstanceByClass(LayerClass) != nullptr;
}