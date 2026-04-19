// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayCueNotify_Actor.h"
#include "GCN_ShieldActive.generated.h"

class UNiagaraSystem;
class UNiagaraComponent;

/**
 * 
 */
UCLASS()
class MAGE_API AGCN_ShieldActive : public AGameplayCueNotify_Actor
{
	GENERATED_BODY()
public:
    AGCN_ShieldActive();

protected:
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Shield")
    TObjectPtr<UNiagaraSystem> ShieldLoopEffect;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Shield")
    FName AttachSocketName = NAME_None;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Shield")
    FVector RelativeLocation = FVector::ZeroVector;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Shield")
    FRotator RelativeRotation = FRotator::ZeroRotator;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Shield")
    FVector RelativeScale = FVector(1.f);

    UPROPERTY(Transient)
    TObjectPtr<UNiagaraComponent> ActiveNiagaraComp;

protected:
    virtual bool OnActive_Implementation(AActor* MyTarget, const FGameplayCueParameters& Parameters) override;
    virtual bool WhileActive_Implementation(AActor* MyTarget, const FGameplayCueParameters& Parameters) override;
    virtual bool OnRemove_Implementation(AActor* MyTarget, const FGameplayCueParameters& Parameters) override;

    USceneComponent* ResolveAttachComponent(AActor* MyTarget, const FGameplayCueParameters& Parameters) const;
    void SpawnLoopEffect(AActor* MyTarget, const FGameplayCueParameters& Parameters);
    void DestroyLoopEffect();
};
