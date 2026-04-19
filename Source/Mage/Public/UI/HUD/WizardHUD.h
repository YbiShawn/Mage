// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "WizardHUD.generated.h"

class UWizardUserWidget;
class UWizardOverlayWidgetController;
class UAbilitySystemComponent;
class UAttributeSet;
struct FWizardWidgetControllerParams;

/**
 * 
 */
UCLASS()
class MAGE_API AWizardHUD : public AHUD
{
	GENERATED_BODY()
public:
    void InitOverlay(APlayerController* PC, APlayerState* PS, UAbilitySystemComponent* ASC, UAttributeSet* AS);

    UFUNCTION(BlueprintCallable)
    UWizardOverlayWidgetController* GetOverlayWidgetController(const FWizardWidgetControllerParams& Params);

    UPROPERTY()
    TObjectPtr<UWizardUserWidget> OverlayWidget;

protected:
    UPROPERTY(EditAnywhere, Category = "UI")
    TSubclassOf<UWizardUserWidget> OverlayWidgetClass;

    UPROPERTY(EditAnywhere, Category = "UI")
    TSubclassOf<UWizardOverlayWidgetController> OverlayWidgetControllerClass;

    virtual void BeginPlay() override;

private:

    UPROPERTY()
    TObjectPtr<UWizardOverlayWidgetController> OverlayWidgetController;
};
