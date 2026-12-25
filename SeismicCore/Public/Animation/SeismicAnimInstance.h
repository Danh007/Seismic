#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "GameplayTagContainer.h"
#include "SeismicAnimInstance.generated.h"

class ASeismicCharacter;
class USeismicCMC;
class UAbilitySystemComponent;

UENUM(BlueprintType)
enum class ESeismicMeshRole : uint8
{
	FirstPerson_Arms   UMETA(DisplayName = "First Person Arms"),
	FirstPerson_Torso  UMETA(DisplayName = "First Person Torso"),
	Shadow_Parkour     UMETA(DisplayName = "Shadow / Parkour Leader"),
	AI_FullBody        UMETA(DisplayName = "AI Full Body")
};

/**
 * Base AnimInstance for Seismic character meshes (Arms, Torso, Shadow, and AI).
 * Handles thread-safe state caching, deferred ASC resolution, and GAS tag delegates.
 */
UCLASS(Abstract)
class SEISMICCORE_API USeismicAnimInstance : public UAnimInstance
{
	GENERATED_BODY()

public:
	USeismicAnimInstance(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	//~ Begin UAnimInstance Interface
	virtual void NativeInitializeAnimation() override;
	virtual void NativeBeginPlay() override;
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;
	virtual void NativeThreadSafeUpdateAnimation(float DeltaSeconds) override;
	//~ End UAnimInstance Interface

	virtual void NativeUninitializeAnimation() override;

	//~ Begin Thread-Safe AnimGraph Helpers
	// Thread-safe check for a specific tag. Fully supported in AnimGraph Fast Path. 
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Seismic|GAS", meta = (BlueprintThreadSafe))
	bool HasMatchingGameplayTag(FGameplayTag TagToCheck) const;

	// Thread-safe check for multiple tags. Fully supported in AnimGraph Fast Path. 
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Seismic|GAS", meta = (BlueprintThreadSafe))
	bool HasAllMatchingGameplayTags(const FGameplayTagContainer& TagContainer) const;
	//~ End Thread-Safe AnimGraph Helpers

protected:
	// Attempts to locate and cache the ASC if it wasn't available on frame 0 
	virtual bool TryInitializeASC();
	// Called once the ASC is valid and ready for delegate subscriptions 
	virtual void OnAbilitySystemComponentInitialized(UAbilitySystemComponent* ASC);
	// Worker-thread safe extraction of core movement metrics 
	virtual void UpdateLocomotionData(float DeltaSeconds);
	// Role-specific logic dispatcher (Arms vs Torso vs Shadow) 
	virtual void UpdateRoleSpecificData(float DeltaSeconds);
	// Called on Game Thread whenever ANY gameplay tag count changes on the ASC 
	virtual void OnGameplayTagChanged(const FGameplayTag Tag, int32 NewCount);
	// Calculates procedural sway and movement lag for FPS Arms 
	virtual void UpdateFirstPersonSway(float DeltaSeconds);

public:
	// -------------------------------------------------------------------
	// Dynamic Linked Anim Layer Management
	// -------------------------------------------------------------------

	// Dynamically links an Anim Layer class (e.g., Weapon overlay, Parkour movement layer) 
	UFUNCTION(BlueprintCallable, Category = "Seismic|Animation|Layers")
	void LinkAnimLayer(TSubclassOf<UAnimInstance> LayerClass);

	// Dynamically unlinks an Anim Layer class 
	UFUNCTION(BlueprintCallable, Category = "Seismic|Animation|Layers")
	void UnlinkAnimLayer(TSubclassOf<UAnimInstance> LayerClass);

	// Returns true if the specified Anim Layer class is currently linked to this AnimInstance 
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Seismic|Animation|Layers")
	bool IsAnimLayerLinked(TSubclassOf<UAnimInstance> LayerClass) const;

protected:
	// -------------------------------------------------------------------
	// Configuration & Role Settings
	// -------------------------------------------------------------------

	// Configured per-AnimBP in Class Defaults to dictate worker-thread duties 
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Seismic|Mesh Role")
	ESeismicMeshRole MeshRole = ESeismicMeshRole::Shadow_Parkour;

	// -------------------------------------------------------------------
	// Cached Character Pointers
	// -------------------------------------------------------------------

	// Cached reference to the owning character API 
	UPROPERTY(BlueprintReadOnly, Category = "Seismic|Animation")
	TWeakObjectPtr<ASeismicCharacter> CachedCharacter;

	// Cached reference to the custom movement component 
	UPROPERTY(BlueprintReadOnly, Category = "Seismic|Animation")
	TWeakObjectPtr<USeismicCMC> CachedCMC;

	// Cached pointer to the resolved ASC (PlayerState or Character owned) 
	UPROPERTY(BlueprintReadOnly, Category = "Seismic|Animation")
	TWeakObjectPtr<UAbilitySystemComponent> CachedASC;

	// Flag indicating if GAS delegates have successfully bound 
	UPROPERTY(BlueprintReadOnly, Category = "Seismic|Animation")
	bool bASCInitialized = false;

	// -------------------------------------------------------------------
	// Event-Driven GAS Tag Cache
	// -------------------------------------------------------------------

	// Cached container of all active gameplay tags on the ASC 
	UPROPERTY(BlueprintReadOnly, Category = "Seismic|GAS", meta = (AllowPrivateAccess = "true"))
	FGameplayTagContainer ActiveGameplayTags;

	// Delegate handle for generic tag updates 
	FDelegateHandle GenericTagDelegateHandle;

	// -------------------------------------------------------------------
	// Thread-Safe Fast Path Locomotion Data
	// Read directly in AnimGraph worker threads without main-thread locks
	// -------------------------------------------------------------------

	UPROPERTY(BlueprintReadOnly, Category = "Seismic|Locomotion", meta = (AllowPrivateAccess = "true"))
	FVector WorldVelocity = FVector::ZeroVector;

	UPROPERTY(BlueprintReadOnly, Category = "Seismic|Locomotion", meta = (AllowPrivateAccess = "true"))
	FVector WorldAcceleration = FVector::ZeroVector;

	UPROPERTY(BlueprintReadOnly, Category = "Seismic|Locomotion", meta = (AllowPrivateAccess = "true"))
    FRotator ActorRotation = FRotator::ZeroRotator;

    UPROPERTY(BlueprintReadOnly, Category = "Seismic|Locomotion", meta = (AllowPrivateAccess = "true"))
    FRotator ControlRotation = FRotator::ZeroRotator;

    UPROPERTY(BlueprintReadOnly, Category = "Seismic|Locomotion", meta = (AllowPrivateAccess = "true"))
    FRotator ControlActorDeltaRotation = FRotator::ZeroRotator;

	UPROPERTY(BlueprintReadOnly, Category = "Seismic|Locomotion", meta = (AllowPrivateAccess = "true"))
	float GroundSpeed = 0.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Seismic|Locomotion", meta = (AllowPrivateAccess = "true"))
	float LocomotionDirection = 0.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Seismic|Locomotion", meta = (AllowPrivateAccess = "true"))
	float PitchAngle = 0.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Seismic|Locomotion", meta = (AllowPrivateAccess = "true"))
	bool bIsMoving = false;

	UPROPERTY(BlueprintReadOnly, Category = "Seismic|Locomotion", meta = (AllowPrivateAccess = "true"))
	bool bHasAcceleration = false;

	UPROPERTY(BlueprintReadOnly, Category = "Seismic|Locomotion", meta = (AllowPrivateAccess = "true"))
	bool bIsFalling = false;

	UPROPERTY(BlueprintReadOnly, Category = "Seismic|Locomotion", meta = (AllowPrivateAccess = "true"))
	bool bIsCrouching = false;



	// -------------------------------------------------------------------
	// First-Person Arms Procedural Sway (Thread-Safe)
	// -------------------------------------------------------------------

	// Configurable sway interpolation speed 
	UPROPERTY(EditDefaultsOnly, Category = "Seismic|First Person|Config")
	float SwayInterpSpeed = 10.0f;

	// Maximum angular sway offset (degrees) 
	UPROPERTY(EditDefaultsOnly, Category = "Seismic|First Person|Config")
	float MaxSwayAngle = 5.0f;

	// Multiplier for camera rotation input to sway intensity 
	UPROPERTY(EditDefaultsOnly, Category = "Seismic|First Person|Config")
	float SwayRotationMultiplier = 0.05f;

	// Smoothed angular sway offset for FPS arms (Yaw = Left/Right, Pitch = Up/Down) 
	UPROPERTY(BlueprintReadOnly, Category = "Seismic|First Person", meta = (AllowPrivateAccess = "true"))
	FRotator SwayRotationOffset = FRotator::ZeroRotator;

	// Smoothed translational lag offset for FPS arms (Z = Jump/Fall Lag, Y = Strafe Lag) 
	UPROPERTY(BlueprintReadOnly, Category = "Seismic|First Person", meta = (AllowPrivateAccess = "true"))
	FVector SwayLocationOffset = FVector::ZeroVector;

	// Cached previous frame aim rotation for delta calculation 
	FRotator PreviousAimRotation = FRotator::ZeroRotator;
};