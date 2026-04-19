// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/GA_WizardGameplayAbility.h"
#include "Player/WizardPlayerState.h"
#include "Character/WizardCharacterBase.h"
#include "Player/WizardPlayerController.h"
#include "AbilitySystem/WizardAbilitySystemComponent.h"

UGA_WizardGameplayAbility::UGA_WizardGameplayAbility()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
}

AWizardCharacterBase* UGA_WizardGameplayAbility::GetWizardCharacterFromActorInfo() const
{
	return Cast<AWizardCharacterBase>(GetAvatarActorFromActorInfo());;
}

AWizardPlayerController* UGA_WizardGameplayAbility::GetWizardPlayerControllerFromActorInfo() const
{
	if (AWizardPlayerState* PS = GetWizardPlayerStateFromActorInfo())
	{
		return Cast<AWizardPlayerController>(PS->GetPlayerController());
	}
	return nullptr;
}

AWizardPlayerState* UGA_WizardGameplayAbility::GetWizardPlayerStateFromActorInfo() const
{
	return Cast<AWizardPlayerState>(GetOwningActorFromActorInfo());
}

UWizardAbilitySystemComponent* UGA_WizardGameplayAbility::GetWizardASCFromActorInfo() const
{
	return Cast<UWizardAbilitySystemComponent>(GetAbilitySystemComponentFromActorInfo());
}
