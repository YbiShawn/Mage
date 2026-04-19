// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/WizardAttributeSet.h"
#include "AbilitySystemComponent.h"
#include "Character/WizardCharacterBase.h"
#include "GameplayEffectExtension.h"
#include <Net/UnrealNetwork.h>

UWizardAttributeSet::UWizardAttributeSet()
{
}

void UWizardAttributeSet::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME_CONDITION_NOTIFY(UWizardAttributeSet, Health, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UWizardAttributeSet, MaxHealth, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UWizardAttributeSet, Mana, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UWizardAttributeSet, MaxMana, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UWizardAttributeSet, MoveSpeed, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UWizardAttributeSet, SpellPower, COND_None, REPNOTIFY_Always);
}

void UWizardAttributeSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);

	if (Attribute == GetHealthAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.f, GetMaxHealth());
	}
	else if (Attribute == GetManaAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.f, GetMaxMana());
	}
}

void UWizardAttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
    Super::PostGameplayEffectExecute(Data);

    if (Data.EvaluatedData.Attribute == GetIncomingDamageAttribute())
    {
        float LocalDamage = GetIncomingDamage();
        SetIncomingDamage(0.f);

        if (LocalDamage <= 0.f)
        {
            return;
        }

        UAbilitySystemComponent* TargetASC = &Data.Target;
        static const FGameplayTag ShieldActiveTag =
            FGameplayTag::RequestGameplayTag(FName("State.Shield"));

        if (TargetASC && TargetASC->HasMatchingGameplayTag(ShieldActiveTag))
        {
            FGameplayTagContainer ShieldTags;
            ShieldTags.AddTag(ShieldActiveTag);

            // 挡住这次伤害，并把护盾效果移除
            TargetASC->RemoveActiveEffectsWithGrantedTags(ShieldTags);
            return;
        }

        const float NewHealth = FMath::Clamp(GetHealth() - LocalDamage, 0.f, GetMaxHealth());
        SetHealth(NewHealth);

        if (AWizardCharacterBase* WizardCharacter = Cast<AWizardCharacterBase>(Data.Target.GetAvatarActor()))
        {
            AActor* DamageCauser = Data.EffectSpec.GetContext().GetEffectCauser();

            if (NewHealth <= 0.f)
            {
                WizardCharacter->HandleDeath(DamageCauser);
            }
            else
            {
                WizardCharacter->HandleHitReact(DamageCauser);
            }
        }
    }
    else if (Data.EvaluatedData.Attribute == GetHealthAttribute())
    {
        SetHealth(FMath::Clamp(GetHealth(), 0.f, GetMaxHealth()));
    }
    else if (Data.EvaluatedData.Attribute == GetManaAttribute())
    {
        SetMana(FMath::Clamp(GetMana(), 0.f, GetMaxMana()));
    }
}

void UWizardAttributeSet::OnRep_Health(const FGameplayAttributeData& OldValue) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UWizardAttributeSet, Health, OldValue);
}

void UWizardAttributeSet::OnRep_MaxHealth(const FGameplayAttributeData& OldValue) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UWizardAttributeSet, MaxHealth, OldValue);
}

void UWizardAttributeSet::OnRep_Mana(const FGameplayAttributeData& OldValue) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UWizardAttributeSet, Mana, OldValue);
}

void UWizardAttributeSet::OnRep_MaxMana(const FGameplayAttributeData& OldValue) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UWizardAttributeSet, MaxMana, OldValue);
}

void UWizardAttributeSet::OnRep_MoveSpeed(const FGameplayAttributeData& OldValue) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UWizardAttributeSet, MoveSpeed, OldValue);
}

void UWizardAttributeSet::OnRep_SpellPower(const FGameplayAttributeData& OldValue) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UWizardAttributeSet, SpellPower, OldValue);
}
