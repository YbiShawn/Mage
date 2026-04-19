// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/HUD/WizardHUD.h"
#include "UI/WidgetController/WizardOverlayWidgetController.h"
#include "UI/Widget/WizardUserWidget.h"

void AWizardHUD::InitOverlay(APlayerController* PC, APlayerState* PS, UAbilitySystemComponent* ASC, UAttributeSet* AS)
{
    if (OverlayWidget)
    {
        return;
    }

    checkf(OverlayWidgetClass, TEXT("OverlayWidgetClass is not set on BP_MageHUD"));
    checkf(OverlayWidgetControllerClass, TEXT("OverlayWidgetControllerClass is not set on BP_MageHUD"));

    UUserWidget* CreatedWidget = CreateWidget<UUserWidget>(GetWorld(), OverlayWidgetClass);
    OverlayWidget = Cast<UWizardUserWidget>(CreatedWidget);
    checkf(OverlayWidget, TEXT("OverlayWidgetClass must inherit from UWizardUserWidget"));

    const FWizardWidgetControllerParams Params(PC, PS, ASC, AS);
    UWizardOverlayWidgetController* Controller = GetOverlayWidgetController(Params);

    OverlayWidget->SetWidgetController(Controller);
    Controller->BroadcastInitialValues();
    OverlayWidget->AddToViewport();
}

UWizardOverlayWidgetController* AWizardHUD::GetOverlayWidgetController(const FWizardWidgetControllerParams& Params)
{
    if (!OverlayWidgetController)
    {
        check(OverlayWidgetControllerClass);
        OverlayWidgetController = NewObject<UWizardOverlayWidgetController>(this, OverlayWidgetControllerClass);
        OverlayWidgetController->SetWidgetControllerParams(Params);
        OverlayWidgetController->BindCallbacksToDependencies();
    }

    return OverlayWidgetController;
}

void AWizardHUD::BeginPlay() 
{
    
}
