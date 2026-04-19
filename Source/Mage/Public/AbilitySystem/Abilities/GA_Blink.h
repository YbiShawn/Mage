// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/GA_WizardGameplayAbility.h"
#include "GA_Blink.generated.h"

/**
 * 
 */
UCLASS()
class MAGE_API UGA_Blink : public UGA_WizardGameplayAbility
{
	GENERATED_BODY()
	
public:
    UGA_Blink();

    virtual void ActivateAbility(
        const FGameplayAbilitySpecHandle Handle,
        const FGameplayAbilityActorInfo* ActorInfo,
        const FGameplayAbilityActivationInfo ActivationInfo,
        const FGameplayEventData* TriggerEventData) override;

protected:
    UPROPERTY(EditDefaultsOnly, Category = "Blink")
    float BlinkDistance = 600.f;

    UPROPERTY(EditDefaultsOnly, Category = "Blink")
    TObjectPtr<UAnimMontage> CastMontage;
};
