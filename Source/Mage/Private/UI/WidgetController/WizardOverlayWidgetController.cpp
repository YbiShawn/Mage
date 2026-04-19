// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WidgetController/WizardOverlayWidgetController.h"
#include "AbilitySystem/WizardAttributeSet.h"
#include "AbilitySystem/WizardAbilitySystemComponent.h"

void UWizardOverlayWidgetController::BroadcastInitialValues()
{
    BroadcastHealth();
    BroadcastMana();
    BroadcastAllSkills();
    BroadcastShieldState();
}

void UWizardOverlayWidgetController::BindCallbacksToDependencies()
{
    if (!AbilitySystemComponent || !GetWizardAS())
    {
        return;
    }

    AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(GetWizardAS()->GetHealthAttribute())
        .AddUObject(this, &UWizardOverlayWidgetController::HandleHealthChanged);

    AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(GetWizardAS()->GetMaxHealthAttribute())
        .AddUObject(this, &UWizardOverlayWidgetController::HandleMaxHealthChanged);

    AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(GetWizardAS()->GetManaAttribute())
        .AddUObject(this, &UWizardOverlayWidgetController::HandleManaChanged);

    AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(GetWizardAS()->GetMaxManaAttribute())
        .AddUObject(this, &UWizardOverlayWidgetController::HandleMaxManaChanged);

    if (ShieldSkill.ActiveStateTag.IsValid())
    {
        AbilitySystemComponent->RegisterGameplayTagEvent(ShieldSkill.ActiveStateTag, EGameplayTagEventType::NewOrRemoved)
            .AddUObject(this, &UWizardOverlayWidgetController::HandleShieldTagChanged);
    }

    StartCooldownRefresh();
}

void UWizardOverlayWidgetController::BeginDestroy()
{
    StopCooldownRefresh();
    Super::BeginDestroy();
}

void UWizardOverlayWidgetController::HandleHealthChanged(const FOnAttributeChangeData& Data)
{
    BroadcastHealth();
}

void UWizardOverlayWidgetController::HandleMaxHealthChanged(const FOnAttributeChangeData& Data)
{
    BroadcastHealth();
}

void UWizardOverlayWidgetController::HandleManaChanged(const FOnAttributeChangeData& Data)
{
    BroadcastMana();
}

void UWizardOverlayWidgetController::HandleMaxManaChanged(const FOnAttributeChangeData& Data)
{
    BroadcastMana();
}

void UWizardOverlayWidgetController::HandleShieldTagChanged(const FGameplayTag Tag, int32 NewCount)
{
    OnShieldActiveChanged.Broadcast(NewCount > 0);
    BroadcastSkill(ShieldSkill);
}

void UWizardOverlayWidgetController::StartCooldownRefresh()
{
    UWorld* World = GetWorld();
    if (!World)
    {
        return;
    }

    World->GetTimerManager().SetTimer(
        CooldownRefreshTimerHandle,
        this,
        &UWizardOverlayWidgetController::RefreshCooldowns,
        CooldownRefreshRate,
        true);
}

void UWizardOverlayWidgetController::StopCooldownRefresh()
{
    UWorld* World = GetWorld();
    if (!World)
    {
        return;
    }

    World->GetTimerManager().ClearTimer(CooldownRefreshTimerHandle);
}

void UWizardOverlayWidgetController::RefreshCooldowns()
{
    BroadcastAllSkills();
}

void UWizardOverlayWidgetController::BroadcastHealth()
{
    if (!GetWizardAS())
    {
        return;
    }

    OnHealthChanged.Broadcast(
        GetWizardAS()->GetHealth(),
        GetWizardAS()->GetMaxHealth());
}

void UWizardOverlayWidgetController::BroadcastMana()
{
    if (!GetWizardAS())
    {
        return;
    }

    OnManaChanged.Broadcast(
        GetWizardAS()->GetMana(),
        GetWizardAS()->GetMaxMana());
}

void UWizardOverlayWidgetController::BroadcastShieldState()
{
    const bool bShieldActive =
        GetWizardASC() &&
        GetWizardASC()->HasMatchingGameplayTagSafe(ShieldSkill.ActiveStateTag);

    OnShieldActiveChanged.Broadcast(bShieldActive);
}

void UWizardOverlayWidgetController::BroadcastAllSkills()
{
    BroadcastSkill(FireballSkill);
    BroadcastSkill(ShieldSkill);
    BroadcastSkill(BlinkSkill);
}

void UWizardOverlayWidgetController::BroadcastSkill(const FWizardSkillPresentation& SkillSpec)
{
    const FWizardSkillSlotUIData Data = BuildSkillSlotData(SkillSpec);

    switch (SkillSpec.InputID)
    {
    case EWizardAbilityInputID::Fireball:
        OnFireballSlotChanged.Broadcast(Data);
        break;

    case EWizardAbilityInputID::Shield:
        OnShieldSlotChanged.Broadcast(Data);
        break;

    case EWizardAbilityInputID::Blink:
        OnBlinkSlotChanged.Broadcast(Data);
        break;

    default:
        break;
    }
}

bool UWizardOverlayWidgetController::HasGrantedAbility(EWizardAbilityInputID InputID) const
{
    const UWizardAbilitySystemComponent* ASC = GetWizardASC();
    if (!ASC)
    {
        return false;
    }

    const int32 DesiredInputID = static_cast<int32>(InputID);

    for (const FGameplayAbilitySpec& Spec : ASC->GetActivatableAbilities())
    {
        if (Spec.InputID == DesiredInputID)
        {
            return true;
        }
    }

    return false;
}

FWizardSkillSlotUIData UWizardOverlayWidgetController::BuildSkillSlotData(const FWizardSkillPresentation& SkillSpec) const
{
    FWizardSkillSlotUIData Data;
    Data.AbilityTag = SkillSpec.AbilityTag;
    Data.CooldownTag = SkillSpec.CooldownTag;
    Data.Icon = SkillSpec.Icon;
    Data.KeyText = SkillSpec.KeyText;
    Data.InputID = SkillSpec.InputID;
    Data.bGranted = HasGrantedAbility(SkillSpec.InputID);

    if (const UWizardAbilitySystemComponent* ASC = GetWizardASC())
    {
        float Remaining = 0.f;
        float Duration = 0.f;

        const bool bHasCooldown =
            ASC->GetCooldownRemainingAndDurationForTag(SkillSpec.CooldownTag, Remaining, Duration);

        Data.bOnCooldown = bHasCooldown && Remaining > 0.f;
        Data.CooldownRemaining = Remaining;
        Data.CooldownDuration = Duration;
        Data.bActive = ASC->HasMatchingGameplayTagSafe(SkillSpec.ActiveStateTag);
    }

    return Data;
}
