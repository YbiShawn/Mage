// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "AbilitySystemInterface.h"
#include "WizardPlayerState.generated.h"

class UWizardAttributeSet;
class UWizardAbilitySystemComponent;

/**
 * 
 */
UCLASS()
class MAGE_API AWizardPlayerState : public APlayerState, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	AWizardPlayerState();

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	UWizardAbilitySystemComponent* GetWizardASC() const;
	UWizardAttributeSet* GetWizardAttributeSet() const;

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	void AddKill();
	void AddDeath();
	void AddScore(int32 Delta);

	UPROPERTY(ReplicatedUsing = OnRep_Kills, BlueprintReadOnly, Category="Score")
	int32 Kills = 0;

	UPROPERTY(ReplicatedUsing = OnRep_Deaths, BlueprintReadOnly, Category = "Score")
	int32 Deaths = 0;

	UPROPERTY(ReplicatedUsing = OnRep_ScoreValue, BlueprintReadOnly, Category = "Score")
	int32 ScoreValue = 0;

protected:
	UPROPERTY()
	TObjectPtr<UWizardAttributeSet> AttributeSet;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GAS")
	TObjectPtr<UWizardAbilitySystemComponent> AbilitySystemComponent;

	UFUNCTION()
	void OnRep_Kills(int32 OldKills);

	UFUNCTION()
	void OnRep_Deaths(int32 OldDeaths);

	UFUNCTION()
	void OnRep_ScoreValue(int32 OldScoreValue);
};
