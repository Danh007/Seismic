#include "Player/SeismicHeroComponent.h"
#include "Input/SeismicInputConfig.h"
#include "Input/SeismicInputComponent.h"
#include "Character/SeismicPlayerCharacter.h"
#include "GAS/SeismicAbilitySystemComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Log/Log.h"

USeismicHeroComponent::USeismicHeroComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
    PrimaryComponentTick.bStartWithTickEnabled = false;
}

USeismicAbilitySystemComponent* USeismicHeroComponent::GetSeismicAbilitySystemComponent() const
{
    APawn* Pawn = GetPawn<APawn>();
    if (!Pawn)
    {
        return nullptr;
    }

    // Cast the Pawn to our base character interface or directly get its ASC
    if (IAbilitySystemInterface* ASI = Cast<IAbilitySystemInterface>(Pawn))
    {
        return Cast<USeismicAbilitySystemComponent>(ASI->GetAbilitySystemComponent());
    }

    return nullptr;
}

void USeismicHeroComponent::InitializePlayerInput(UInputComponent* PlayerInputComponent)
{
    USeismicInputComponent* SeismicInputComp = Cast<USeismicInputComponent>(PlayerInputComponent);
    if (!SeismicInputComp || !InputConfig)
    {
        return;
    }

    // Use FindTag to ensure we don't bind against invalid/unregistered tags
    const FGameplayTag MoveTag = FGameplayTag::RequestGameplayTag(FName("InputTag.Native.Move"), false);
    const FGameplayTag LookTag = FGameplayTag::RequestGameplayTag(FName("InputTag.Native.Look"), false);

    SeismicInputComp->BindNativeAction(InputConfig, MoveTag, ETriggerEvent::Triggered, this, &ThisClass::Input_Move);
    SeismicInputComp->BindNativeAction(InputConfig, LookTag, ETriggerEvent::Triggered, this, &ThisClass::Input_Look);

    SeismicInputComp->BindAbilityActions(
        InputConfig, 
        this, 
        &ThisClass::Input_AbilityTagPressed, 
        &ThisClass::Input_AbilityTagReleased
    );
}

void USeismicHeroComponent::Input_Move(const FInputActionValue& InputActionValue)
{
    APawn* Pawn = GetPawn<APawn>();
    AController* Controller = Pawn ? Pawn->GetController() : nullptr;

    if (Controller && Pawn)
    {
        const FVector2D Value = InputActionValue.Get<FVector2D>();
        const FRotator MovementRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
        if (Value.Y != 0.0f)
        {
            // Forward/Backward
            const FVector Direction = MovementRotation.RotateVector(FVector::ForwardVector);
            Pawn->AddMovementInput(Direction, Value.Y);
        }

        if (Value.X != 0.0f)
        {
            // Right/Left
            const FVector Direction = MovementRotation.RotateVector(FVector::RightVector);
            Pawn->AddMovementInput(Direction, Value.X);
        }
    }
}

void USeismicHeroComponent::Input_Look(const FInputActionValue& InputActionValue)
{
    APawn* Pawn = GetPawn<APawn>();
    if (!Pawn) return;

    const FVector2D Value = InputActionValue.Get<FVector2D>();

    if (Value.X != 0.0f)
    {
        Pawn->AddControllerYawInput(Value.X);
    }

    if (Value.Y != 0.0f)
    {
        Pawn->AddControllerPitchInput(Value.Y);
    }
}

void USeismicHeroComponent::Input_AbilityTagPressed(FGameplayTag InputTag)
{
    if (USeismicAbilitySystemComponent* SeismicASC = GetSeismicAbilitySystemComponent())
    {
        SeismicASC->AbilityInputTagPressed(InputTag);
    }
}

void USeismicHeroComponent::Input_AbilityTagReleased(FGameplayTag InputTag)
{
    if (USeismicAbilitySystemComponent* SeismicASC = GetSeismicAbilitySystemComponent())
    {
        SeismicASC->AbilityInputTagReleased(InputTag);
    }
}