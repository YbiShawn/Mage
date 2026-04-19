// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "Types/WizardInputTypes.h"
#include "GA_WizardGameplayAbility.generated.h"

class AWizardCharacterBase;
class AWizardPlayerController;
class AWizardPlayerState;
class UWizardAbilitySystemComponent;

/**
 * 
 */
UCLASS()
class MAGE_API UGA_WizardGameplayAbility : public UGameplayAbility
{
	GENERATED_BODY()
public:
	UGA_WizardGameplayAbility();

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Ability")
    EWizardAbilityInputID AbilityInputID = EWizardAbilityInputID::None;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Ability")
    FGameplayTag AbilityTag;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Ability")
    FGameplayTag CooldownTag;

protected:
    AWizardCharacterBase* GetWizardCharacterFromActorInfo() const;
    AWizardPlayerController* GetWizardPlayerControllerFromActorInfo() const;
    AWizardPlayerState* GetWizardPlayerStateFromActorInfo() const;
    UWizardAbilitySystemComponent* GetWizardASCFromActorInfo() const;
};
