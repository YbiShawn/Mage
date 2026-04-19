// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/GA_Blink.h"
#include "Character/WizardCharacterBase.h"

UGA_Blink::UGA_Blink()
{
	AbilityInputID = EWizardAbilityInputID::Blink;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::ServerOnly;
}

void UGA_Blink::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	if (!CommitAbility(Handle, ActorInfo, ActivationInfo)) {
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	AWizardCharacterBase* WizardCharacter = GetWizardCharacterFromActorInfo();

	if (!WizardCharacter) {
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	if (CastMontage) {
		WizardCharacter->PlayAnimMontage(CastMontage);
	}

	FRotator FacingRot = WizardCharacter->GetActorRotation();
	if (AController* Controller = WizardCharacter->GetController()) {
		FacingRot = Controller->GetControlRotation();
	}
	FacingRot.Pitch = 0.f;
	FacingRot.Roll = 0.f;
	
	const FVector BlinkDir = FacingRot.Vector().GetSafeNormal();
	const FVector TargetLocation = WizardCharacter->GetActorLocation() + BlinkDir * BlinkDistance;

	FHitResult SweepHit;
	WizardCharacter->SetActorLocation(
		TargetLocation,
		true,
		&SweepHit,
		ETeleportType::TeleportPhysics);
	WizardCharacter->ForceNetUpdate();

	EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}
