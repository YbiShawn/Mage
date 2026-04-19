// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "WizardWidgetController.generated.h"


class UAttributeSet;
class UWizardAbilitySystemComponent;
class UWizardAttributeSet;
class AWizardPlayerController;
class AWizardPlayerState;
class UAbilitySystemComponent;

USTRUCT(BlueprintType)
struct FWizardWidgetControllerParams
{
    GENERATED_BODY()

    FWizardWidgetControllerParams() {}

    FWizardWidgetControllerParams(
        APlayerController* InPC,
        APlayerState* InPS,
        UAbilitySystemComponent* InASC,
        UAttributeSet* InAS)
        : PlayerController(InPC)
        , PlayerState(InPS)
        , AbilitySystemComponent(InASC)
        , AttributeSet(InAS)
    {
    }

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    TObjectPtr<APlayerController> PlayerController = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    TObjectPtr<APlayerState> PlayerState = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    TObjectPtr<UAttributeSet> AttributeSet = nullptr;
};

/**
 * 
 */
UCLASS(BlueprintType, Blueprintable)
class MAGE_API UWizardWidgetController : public UObject
{
	GENERATED_BODY()
public:
    UFUNCTION(BlueprintCallable)
    virtual void SetWidgetControllerParams(const FWizardWidgetControllerParams& InParams);

    UFUNCTION(BlueprintCallable)
    virtual void BroadcastInitialValues();

    virtual void BindCallbacksToDependencies();

    virtual UWorld* GetWorld() const override;

protected:
    UPROPERTY(BlueprintReadOnly, Category = "WidgetController")
    TObjectPtr<APlayerController> PlayerController;

    UPROPERTY(BlueprintReadOnly, Category = "WidgetController")
    TObjectPtr<APlayerState> PlayerState;

    UPROPERTY(BlueprintReadOnly, Category = "WidgetController")
    TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;

    UPROPERTY(BlueprintReadOnly, Category = "WidgetController")
    TObjectPtr<UAttributeSet> AttributeSet;

    AWizardPlayerController* GetWizardPC() const;
    AWizardPlayerState* GetWizardPS() const;
    UWizardAbilitySystemComponent* GetWizardASC() const;
    UWizardAttributeSet* GetWizardAS() const;
};
