#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "AbilitySystemComponent.h"

#include "SeismicHealthAttributeSet.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(	FAttributeChangedEvent, 
												UAttributeSet*, AttributeSet, 
												float, OldValue, 
												float, NewValue);

UCLASS()
class SEISMICCORE_API USeismicHealthAttributeSet : public UAttributeSet
{
	GENERATED_BODY()

public:
	USeismicHealthAttributeSet();
	
	void GetLifetimeReplicatedProps(TArray< FLifetimeProperty >& OutLifetimeProps) const override;

	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;

	virtual void PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData& Data) override;
	
	// Damage value calculated during a GE. Meta attribute.
	UPROPERTY(VisibleAnywhere)
	FGameplayAttributeData Damage;

	// Current health
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, ReplicatedUsing=OnRep_Health, meta = (HideFromModifiers))
	FGameplayAttributeData Health;

	// Upper limit for health value
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, ReplicatedUsing=OnRep_MaxHealth)
	FGameplayAttributeData MaxHealth;
 
	virtual void PostAttributeChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue) override;

	UFUNCTION()
	void OnRep_Health(const FGameplayAttributeData& OldValue);

	UFUNCTION()
	void OnRep_MaxHealth(const FGameplayAttributeData& OldValue);
 
	UPROPERTY(BlueprintAssignable)
	FAttributeChangedEvent OnHealthChanged;

	// Getters & Setters & Initializers
	ATTRIBUTE_ACCESSORS_BASIC(USeismicHealthAttributeSet, Health);
	ATTRIBUTE_ACCESSORS_BASIC(USeismicHealthAttributeSet, MaxHealth);
	ATTRIBUTE_ACCESSORS_BASIC(USeismicHealthAttributeSet, Damage);
};
