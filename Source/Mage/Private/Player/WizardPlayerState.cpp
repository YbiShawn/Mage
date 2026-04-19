// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/WizardPlayerState.h"
#include "AbilitySystem/WizardAttributeSet.h"
#include "AbilitySystem/WizardAbilitySystemComponent.h"
#include <Net/UnrealNetwork.h>

AWizardPlayerState::AWizardPlayerState()
{
	NetUpdateFrequency = 100.f;

	AbilitySystemComponent = CreateDefaultSubobject<UWizardAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);

	AttributeSet = CreateDefaultSubobject<UWizardAttributeSet>(TEXT("AttributeSet"));

}

UAbilitySystemComponent* AWizardPlayerState::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

UWizardAbilitySystemComponent* AWizardPlayerState::GetWizardASC() const
{
	return AbilitySystemComponent;
}

UWizardAttributeSet* AWizardPlayerState::GetWizardAttributeSet() const
{
	return AttributeSet;
}

void AWizardPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AWizardPlayerState, Kills);
	DOREPLIFETIME(AWizardPlayerState, Deaths);
	DOREPLIFETIME(AWizardPlayerState, ScoreValue);
}

void AWizardPlayerState::AddKill()
{
	++Kills;
	AddScore(1);
}

void AWizardPlayerState::AddDeath()
{
	Deaths++;
}

void AWizardPlayerState::AddScore(int32 Delta)
{
	Score+=Delta;
}

void AWizardPlayerState::OnRep_Kills(int32 OldKills)
{
}

void AWizardPlayerState::OnRep_Deaths(int32 OldDeaths)
{
}

void AWizardPlayerState::OnRep_ScoreValue(int32 OldScoreValue)
{
}
