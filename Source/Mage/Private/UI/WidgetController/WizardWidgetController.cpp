// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WidgetController/WizardWidgetController.h"
#include "AbilitySystem/WizardAbilitySystemComponent.h"
#include "AbilitySystem/WizardAttributeSet.h"
#include "Player/WizardPlayerController.h"
#include "Player/WizardPlayerState.h"

void UWizardWidgetController::SetWidgetControllerParams(const FWizardWidgetControllerParams& InParams)
{
	PlayerController = InParams.PlayerController;
	PlayerState = InParams.PlayerState;
	AbilitySystemComponent = InParams.AbilitySystemComponent;
	AttributeSet = InParams.AttributeSet;
}

void UWizardWidgetController::BroadcastInitialValues()
{
}

void UWizardWidgetController::BindCallbacksToDependencies()
{
}

UWorld* UWizardWidgetController::GetWorld() const
{
	return PlayerController ? PlayerController->GetWorld() : nullptr;
}

AWizardPlayerController* UWizardWidgetController::GetWizardPC() const
{
	return Cast<AWizardPlayerController>(PlayerController);
}

AWizardPlayerState* UWizardWidgetController::GetWizardPS() const
{
	return Cast<AWizardPlayerState>(PlayerState);
}

UWizardAbilitySystemComponent* UWizardWidgetController::GetWizardASC() const
{
	
	return Cast<UWizardAbilitySystemComponent>(AbilitySystemComponent);
}

UWizardAttributeSet* UWizardWidgetController::GetWizardAS() const
{
	return Cast<UWizardAttributeSet>(AttributeSet);
}
