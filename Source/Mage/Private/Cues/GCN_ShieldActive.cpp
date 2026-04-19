// Fill out your copyright notice in the Description page of Project Settings.


#include "Cues/GCN_ShieldActive.h"
#include "Character/WizardCharacterBase.h"
#include <NiagaraFunctionLibrary.h>
#include "NiagaraComponent.h"

AGCN_ShieldActive::AGCN_ShieldActive()
{
	bAutoDestroyOnRemove = true;
}

bool AGCN_ShieldActive::OnActive_Implementation(AActor* MyTarget, const FGameplayCueParameters& Parameters)
{
    SpawnLoopEffect(MyTarget, Parameters);
    return true;
}

bool AGCN_ShieldActive::WhileActive_Implementation(AActor* MyTarget, const FGameplayCueParameters& Parameters)
{
    SpawnLoopEffect(MyTarget, Parameters);
    return true;
}

bool AGCN_ShieldActive::OnRemove_Implementation(AActor* MyTarget, const FGameplayCueParameters& Parameters)
{
    DestroyLoopEffect();
    return true;
}

USceneComponent* AGCN_ShieldActive::ResolveAttachComponent(AActor* MyTarget, const FGameplayCueParameters& Parameters) const
{
    if (Parameters.TargetAttachComponent.IsValid())
    {
        return Parameters.TargetAttachComponent.Get();
    }

    if (const AWizardCharacterBase* WizardCharacter = Cast<AWizardCharacterBase>(MyTarget))
    {
        if (USceneComponent* EffectAttachComp = WizardCharacter->GetEffectAttachComponent())
        {
            return EffectAttachComp;
        }
    }

    return MyTarget ? MyTarget->GetRootComponent() : nullptr;
}

void AGCN_ShieldActive::SpawnLoopEffect(AActor* MyTarget, const FGameplayCueParameters& Parameters)
{
    if (!MyTarget || !ShieldLoopEffect || ActiveNiagaraComp)
    {
        return;
    }

    USceneComponent* AttachComp = ResolveAttachComponent(MyTarget, Parameters);
    if (!AttachComp)
    {
        return;
    }

    ActiveNiagaraComp = UNiagaraFunctionLibrary::SpawnSystemAttached(
        ShieldLoopEffect,
        AttachComp,
        AttachSocketName,
        RelativeLocation,
        RelativeRotation,
        EAttachLocation::KeepRelativeOffset,
        true,
        true,
        ENCPoolMethod::None,
        true);

    if (ActiveNiagaraComp)
    {
        ActiveNiagaraComp->SetWorldScale3D(RelativeScale);
    }
}

void AGCN_ShieldActive::DestroyLoopEffect()
{
    if (ActiveNiagaraComp)
    {
        ActiveNiagaraComp->Deactivate();
        ActiveNiagaraComp->DestroyComponent();
        ActiveNiagaraComp = nullptr;
    }
}
