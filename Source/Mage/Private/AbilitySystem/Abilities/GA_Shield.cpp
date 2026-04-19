#include "AbilitySystem/Abilities/GA_Shield.h"
#include "Character/WizardCharacterBase.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "AbilitySystemComponent.h"
#include "GameplayTagContainer.h"

UGA_Shield::UGA_Shield()
{
    AbilityInputID = EWizardAbilityInputID::Shield;
    NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalPredicted;
}

void UGA_Shield::ActivateAbility(
    const FGameplayAbilitySpecHandle Handle,
    const FGameplayAbilityActorInfo* ActorInfo,
    const FGameplayAbilityActivationInfo ActivationInfo,
    const FGameplayEventData* TriggerEventData)
{
    if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
    {
        EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
        return;
    }

    AWizardCharacterBase* WizardCharacter = GetWizardCharacterFromActorInfo();
    if (!WizardCharacter)
    {
        EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
        return;
    }

    // 可选：防止重复开盾
    if (UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo())
    {
        static const FGameplayTag ShieldActiveTag =
            FGameplayTag::RequestGameplayTag(TEXT("State.Shield.Active"));

        if (ASC->HasMatchingGameplayTag(ShieldActiveTag))
        {
            EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
            return;
        }
    }

    // 真正护盾逻辑只在服务器上
    if (WizardCharacter->HasAuthority())
    {
        ApplyShieldEffectToSelf_ServerOnly();
    }

    // 动画继续用 AbilityTask
    if (CastMontage)
    {
        UAbilityTask_PlayMontageAndWait* MontageTask =
            UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(
                this,
                NAME_None,
                CastMontage,
                1.f);

        if (MontageTask)
        {
            MontageTask->OnCompleted.AddDynamic(this, &UGA_Shield::OnCastMontageCompleted);
            MontageTask->OnBlendOut.AddDynamic(this, &UGA_Shield::OnCastMontageCompleted);
            MontageTask->OnInterrupted.AddDynamic(this, &UGA_Shield::OnCastMontageInterrupted);
            MontageTask->OnCancelled.AddDynamic(this, &UGA_Shield::OnCastMontageInterrupted);
            MontageTask->ReadyForActivation();
            return;
        }
    }

    EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}

void UGA_Shield::ApplyShieldEffectToSelf_ServerOnly()
{
    UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo();
    if (!ASC || !ShieldEffectClass)
    {
        return;
    }

    FGameplayEffectContextHandle ContextHandle = ASC->MakeEffectContext();
    ContextHandle.AddSourceObject(this);

    FGameplayEffectSpecHandle SpecHandle = ASC->MakeOutgoingSpec(ShieldEffectClass, 1.f, ContextHandle);
    if (SpecHandle.IsValid())
    {
        ASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
    }
}

void UGA_Shield::OnCastMontageCompleted()
{
    EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

void UGA_Shield::OnCastMontageInterrupted()
{
    EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
}