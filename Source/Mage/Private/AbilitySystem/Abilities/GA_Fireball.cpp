// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/GA_Fireball.h"
#include "Character/WizardCharacterBase.h"
#include "Actor/WizardProjectile.h"
#include <Abilities/Tasks/AbilityTask_PlayMontageAndWait.h>
#include <Abilities/Tasks/AbilityTask_WaitGameplayEvent.h>

UGA_Fireball::UGA_Fireball()
{
	AbilityInputID = EWizardAbilityInputID::Fireball;
}

void UGA_Fireball::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
    if (!CommitAbility(Handle, ActorInfo, ActivationInfo))// 尝试消耗技能资源（CD / 蓝条）
    {
        EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
        return;
    }
    bProjectileSpawned = false;

    if (!CastMontage)
    {
        EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
        return;
    }

    UAbilityTask_PlayMontageAndWait* MontageTask =
        UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(
            this,
            NAME_None,
            CastMontage);

    MontageTask->OnCompleted.AddDynamic(this, &UGA_Fireball::OnMontageCompleted);
    MontageTask->OnInterrupted.AddDynamic(this, &UGA_Fireball::OnMontageInterruptedOrCancelled);
    MontageTask->OnCancelled.AddDynamic(this, &UGA_Fireball::OnMontageInterruptedOrCancelled);
    MontageTask->ReadyForActivation();

    UAbilityTask_WaitGameplayEvent* EventTask =
        UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(
            this,
            ReleaseEventTag,
            nullptr,
            true,
            true);

    EventTask->EventReceived.AddDynamic(this, &UGA_Fireball::OnReleaseEvent);
    EventTask->ReadyForActivation();

    /*if (AWizardCharacterBase* WizardCharacter = GetWizardCharacterFromActorInfo())
    {
        if (CastMontage)
        {
            WizardCharacter->PlayAnimMontage(CastMontage);
        }

        if (WizardCharacter->HasAuthority())
        {
            SpawnProjectile();
        }
    }*/

    //EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}

void UGA_Fireball::OnReleaseEvent(FGameplayEventData Payload)
{
    if (bProjectileSpawned)
    {
        return;
    }

    bProjectileSpawned = true;

    if (AWizardCharacterBase* WizardCharacter = GetWizardCharacterFromActorInfo())
    {
        if (WizardCharacter->HasAuthority())
        {
            SpawnProjectile();
        }
    }
}

void UGA_Fireball::OnMontageCompleted()
{
    EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

void UGA_Fireball::OnMontageInterruptedOrCancelled()
{
    EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
}

void UGA_Fireball::SpawnProjectile()
{
    AWizardCharacterBase* WizardCharacter = GetWizardCharacterFromActorInfo();
    if (!WizardCharacter || !ProjectileClass)
    {
        return;
    }

    FActorSpawnParameters SpawnParams;
    SpawnParams.Owner = WizardCharacter;
    SpawnParams.Instigator = WizardCharacter;

    AWizardProjectile* Projectile = WizardCharacter->GetWorld()->SpawnActor<AWizardProjectile>(
        ProjectileClass,
        WizardCharacter->GetSpellSpawnLocation(),
        WizardCharacter->GetSpellSpawnRotation(),
        SpawnParams);

    if (Projectile)
    {
        Projectile->InitializeProjectile(GetAbilitySystemComponentFromActorInfo(), DamageEffectClass);
    }
}
