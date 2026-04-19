#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/GA_WizardGameplayAbility.h"
#include "GA_Shield.generated.h"

class UGameplayEffect;
class UAnimMontage;

UCLASS()
class MAGE_API UGA_Shield : public UGA_WizardGameplayAbility
{
    GENERATED_BODY()

public:
    UGA_Shield();

    virtual void ActivateAbility(
        const FGameplayAbilitySpecHandle Handle,
        const FGameplayAbilityActorInfo* ActorInfo,
        const FGameplayAbilityActivationInfo ActivationInfo,
        const FGameplayEventData* TriggerEventData) override;

protected:
    UPROPERTY(EditDefaultsOnly, Category = "Shield")
    TSubclassOf<UGameplayEffect> ShieldEffectClass;

    UPROPERTY(EditDefaultsOnly, Category = "Shield")
    TObjectPtr<UAnimMontage> CastMontage;

protected:
    void ApplyShieldEffectToSelf_ServerOnly();

    UFUNCTION()
    void OnCastMontageCompleted();

    UFUNCTION()
    void OnCastMontageInterrupted();
};