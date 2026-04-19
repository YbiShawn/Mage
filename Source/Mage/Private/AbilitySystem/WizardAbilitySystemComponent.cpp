// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/WizardAbilitySystemComponent.h"

UWizardAbilitySystemComponent::UWizardAbilitySystemComponent()
{
	SetIsReplicated(true);
}

float UWizardAbilitySystemComponent::GetCooldownRemainingForTag(const FGameplayTag& CooldownTag) const
{
    float Remaining = 0.f;
    float Duration = 0.f;
    GetCooldownRemainingAndDurationForTag(CooldownTag, Remaining, Duration);
    return Remaining;
}

bool UWizardAbilitySystemComponent::GetCooldownRemainingAndDurationForTag(const FGameplayTag& CooldownTag, float& OutRemaining, float& OutDuration) const
{
    OutRemaining = 0.f;
    OutDuration = 0.f;

    if (!CooldownTag.IsValid())
    {
        return false;
    }

    FGameplayTagContainer QueryTags;
    QueryTags.AddTag(CooldownTag);

    const FGameplayEffectQuery Query = FGameplayEffectQuery::MakeQuery_MatchAnyOwningTags(QueryTags);
    const TArray<TPair<float, float>> DurationAndRemaining = GetActiveEffectsTimeRemainingAndDuration(Query);

    float BestRemaining = 0.f;
    float BestDuration = 0.f;
    bool bFound = false;

    for (const TPair<float, float>& Pair : DurationAndRemaining)
    {
        const float Remaining = Pair.Key;
        const float Duration = Pair.Value;

        if (!bFound || Remaining > BestRemaining)
        {
            bFound = true;
            BestRemaining = Remaining;
            BestDuration = Duration;
        }
    }

    OutRemaining = BestRemaining;
    OutDuration = BestDuration;
    return bFound;
}

bool UWizardAbilitySystemComponent::HasMatchingGameplayTagSafe(const FGameplayTag& Tag) const
{
    return Tag.IsValid() && HasMatchingGameplayTag(Tag);
}
