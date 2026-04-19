// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UI/WidgetController/WizardWidgetController.h"
#include "GameplayTagContainer.h"
#include "Types/WizardInputTypes.h"
#include "WizardOverlayWidgetController.generated.h"


class UTexture2D;
struct FOnAttributeChangeData;

USTRUCT(BlueprintType)
struct FWizardSkillPresentation
{
    GENERATED_BODY()

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill")
    FGameplayTag AbilityTag;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill")
    FGameplayTag CooldownTag;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill")
    FGameplayTag ActiveStateTag;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill")
    TObjectPtr<UTexture2D> Icon = nullptr;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill")
    FText KeyText = FText::GetEmpty();

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill")
    EWizardAbilityInputID InputID = EWizardAbilityInputID::None;
};

USTRUCT(BlueprintType)
struct FWizardSkillSlotUIData
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category = "Skill")
    FGameplayTag AbilityTag;

    UPROPERTY(BlueprintReadOnly, Category = "Skill")
    FGameplayTag CooldownTag;

    UPROPERTY(BlueprintReadOnly, Category = "Skill")
    TObjectPtr<UTexture2D> Icon = nullptr;

    UPROPERTY(BlueprintReadOnly, Category = "Skill")
    FText KeyText = FText::GetEmpty();

    UPROPERTY(BlueprintReadOnly, Category = "Skill")
    EWizardAbilityInputID InputID = EWizardAbilityInputID::None;

    UPROPERTY(BlueprintReadOnly, Category = "Skill")
    bool bGranted = false;

    UPROPERTY(BlueprintReadOnly, Category = "Skill")
    bool bActive = false;

    UPROPERTY(BlueprintReadOnly, Category = "Skill")
    bool bOnCooldown = false;

    UPROPERTY(BlueprintReadOnly, Category = "Skill")
    float CooldownRemaining = 0.f;

    UPROPERTY(BlueprintReadOnly, Category = "Skill")
    float CooldownDuration = 0.f;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnWizardAttributeChangedSignature, float, CurrentValue, float, MaxValue);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnWizardSkillSlotChangedSignature, const FWizardSkillSlotUIData&, Data);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnWizardBoolChangedSignature, bool, bValue);


/**
 * 
 */
UCLASS(BlueprintType, Blueprintable)
class MAGE_API UWizardOverlayWidgetController : public UWizardWidgetController
{
	GENERATED_BODY()
public:
    virtual void BroadcastInitialValues() override;
    virtual void BindCallbacksToDependencies() override;
    virtual void BeginDestroy() override;

    UPROPERTY(BlueprintAssignable, Category = "GAS|Attributes")
    FOnWizardAttributeChangedSignature OnHealthChanged;

    UPROPERTY(BlueprintAssignable, Category = "GAS|Attributes")
    FOnWizardAttributeChangedSignature OnManaChanged;

    UPROPERTY(BlueprintAssignable, Category = "GAS|Skills")
    FOnWizardSkillSlotChangedSignature OnFireballSlotChanged;

    UPROPERTY(BlueprintAssignable, Category = "GAS|Skills")
    FOnWizardSkillSlotChangedSignature OnShieldSlotChanged;

    UPROPERTY(BlueprintAssignable, Category = "GAS|Skills")
    FOnWizardSkillSlotChangedSignature OnBlinkSlotChanged;

    UPROPERTY(BlueprintAssignable, Category = "GAS|Skills")
    FOnWizardBoolChangedSignature OnShieldActiveChanged;

protected:
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill Spec")
    FWizardSkillPresentation FireballSkill;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill Spec")
    FWizardSkillPresentation ShieldSkill;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill Spec")
    FWizardSkillPresentation BlinkSkill;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UI")
    float CooldownRefreshRate = 0.05f;

private:
    FTimerHandle CooldownRefreshTimerHandle;

    void HandleHealthChanged(const FOnAttributeChangeData& Data);
    void HandleMaxHealthChanged(const FOnAttributeChangeData& Data);
    void HandleManaChanged(const FOnAttributeChangeData& Data);
    void HandleMaxManaChanged(const FOnAttributeChangeData& Data);

    void HandleShieldTagChanged(const FGameplayTag Tag, int32 NewCount);

    void StartCooldownRefresh();
    void StopCooldownRefresh();
    void RefreshCooldowns();

    void BroadcastHealth();
    void BroadcastMana();
    void BroadcastShieldState();
    void BroadcastAllSkills();
    void BroadcastSkill(const FWizardSkillPresentation& SkillSpec);

    bool HasGrantedAbility(EWizardAbilityInputID InputID) const;
    FWizardSkillSlotUIData BuildSkillSlotData(const FWizardSkillPresentation& SkillSpec) const;

};
