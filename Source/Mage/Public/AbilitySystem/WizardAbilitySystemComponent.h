// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "WizardAbilitySystemComponent.generated.h"

/**
 * 
 */
UCLASS()
class MAGE_API UWizardAbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()

public:
	UWizardAbilitySystemComponent();

	UFUNCTION(BlueprintCallable, Category = "Wizard|Cooldown")
	float GetCooldownRemainingForTag(const FGameplayTag& CooldownTag) const;

	UFUNCTION(BlueprintCallable, Category = "Wizard|Cooldown")
	bool GetCooldownRemainingAndDurationForTag(
		const FGameplayTag& CooldownTag,
		float& OutRemaining,
		float& OutDuration) const;

	UFUNCTION(BlueprintCallable, Category = "Wizard|Tags")
	bool HasMatchingGameplayTagSafe(const FGameplayTag& Tag) const;
	
};
