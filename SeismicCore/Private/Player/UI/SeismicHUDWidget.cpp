#include "Player/UI/SeismicHUDWidget.h"
#include "AbilitySystemComponent.h"
#include "GAS/SeismicHealthAttributeSet.h"

void USeismicHUDWidget::InitializeHUDWidget(UAbilitySystemComponent* InASC)
{
    if (!InASC) return;

    AbilitySystemComponent = InASC;

    // Bind to Health attribute changes in C++
    AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(USeismicHealthAttributeSet::GetHealthAttribute()
    ).AddUObject(this, &USeismicHUDWidget::HandleHealthChanged);

    AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(USeismicHealthAttributeSet::GetMaxHealthAttribute()
    ).AddUObject(this, &USeismicHUDWidget::HandleMaxHealthChanged);

    // Notify Blueprint that binding is complete
    OnHUDInitialized();

    // Broadcast initial values to set starting bar fills
    if (const USeismicHealthAttributeSet* HealthSet = AbilitySystemComponent->GetSet<USeismicHealthAttributeSet>())
    {
        OnHealthChanged(HealthSet->GetHealth(), HealthSet->GetMaxHealth());
    }
}

void USeismicHUDWidget::HandleHealthChanged(const FOnAttributeChangeData& Data)
{
    if (const USeismicHealthAttributeSet* HealthSet = AbilitySystemComponent->GetSet<USeismicHealthAttributeSet>())
    {
        OnHealthChanged(Data.NewValue, HealthSet->GetMaxHealth());
    }
}

void USeismicHUDWidget::HandleMaxHealthChanged(const FOnAttributeChangeData& Data)
{
    if (const USeismicHealthAttributeSet* HealthSet = AbilitySystemComponent->GetSet<USeismicHealthAttributeSet>())
    {
        OnHealthChanged(HealthSet->GetHealth(), Data.NewValue);
    }
}