// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "Types/WizardInputTypes.h"
#include "WizardCharacterBase.generated.h"

class UAbilitySystemComponent;
class UWizardAbilitySystemComponent;
class UWizardAttributeSet;
class USpringArmComponent;
class UCameraComponent;
class UGameplayAbility;
class UGameplayEffect;

struct FInputActionValue;

UCLASS()
class MAGE_API AWizardCharacterBase : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AWizardCharacterBase();

	virtual void PossessedBy(AController* NewController) override;
	virtual void OnRep_PlayerState() override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	UFUNCTION(BlueprintCallable, Category = "Wizard|Ability")
	UWizardAbilitySystemComponent* GetWizardASC() const;

	UFUNCTION(BlueprintCallable, Category = "Wizard|Ability")
	UWizardAttributeSet* GetWizardAttributeSet() const;

	UFUNCTION(BlueprintCallable, Category = "Wizard|Combat")
	FVector GetSpellSpawnLocation() const;

	UFUNCTION(BlueprintCallable, Category = "Wizard|Combat")
	FRotator GetSpellSpawnRotation() const;

	UFUNCTION(BlueprintCallable, Category = "Wizard|Combat")
	USceneComponent* GetEffectAttachComponent() const;

	UFUNCTION(BlueprintCallable, Category = "Wizard|State")
	bool IsDead() const { return bDead; }

	UFUNCTION(BlueprintCallable, Category = "Wizard|State")
	virtual void HandleDeath(AActor* KillerActor);

	UFUNCTION(NetMulticast, Reliable)
	void MulticastHandleDeath();

	UFUNCTION(BlueprintCallable, Category = "Wizard|State")
	virtual void HandleRespawn();

	UFUNCTION(BlueprintCallable, Category = "Wizard|Combat")
	virtual void HandleHitReact(AActor* DamageCauser);

	UFUNCTION(NetMulticast, Reliable)
	void MulticastHandleHitReact();

	void SetRunning(bool bNewRunning);

	UFUNCTION(Server, Reliable)
	void ServerSetRunning(bool bNewRunning);

	void AbilityInputPressed(EWizardAbilityInputID InputID);
	void AbilityInputReleased(EWizardAbilityInputID InputID);

	UFUNCTION(BlueprintImplementableEvent)
	void BP_OnDeath();

	UFUNCTION(BlueprintImplementableEvent)
	void BP_OnRespawn();

	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Components")
	TObjectPtr<USpringArmComponent> CameraBoom;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UCameraComponent> FollowCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> Weapon;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> SpellSpawnPoint;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> EffectAttachComponent;

	UPROPERTY()
	TObjectPtr<class AWizardPlayerState> CachedWizardPlayerState;

	UPROPERTY()
	TObjectPtr<UWizardAbilitySystemComponent> CachedASC;

	UPROPERTY()
	TObjectPtr<UWizardAttributeSet> CachedAttributeSet;

	UPROPERTY(EditDefaultsOnly, Category = "Abilities")
	TArray<TSubclassOf<UGameplayAbility>> DefaultAbilities;

	UPROPERTY(EditDefaultsOnly, Category = "Abilities")
	TSubclassOf<UGameplayEffect> DefaultAttributesEffect;

	UPROPERTY(Replicated, BlueprintReadOnly, Category="State")
	bool bDead = false;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement")
	float BaseWalkSpeed = 600.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement")
	float RunSpeed = 1200.f;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Movement")
	bool bRunning = false;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat")
	TObjectPtr<class UAnimMontage> HitReactMontage;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat")
	TObjectPtr<class UAnimMontage> DeathMontage;

	void InitializeAbilityActorInfo();
	void GrantDefaultAbilities();
	void ApplyDefaultAttributes();


//public:	
//	// Called every frame
//	virtual void Tick(float DeltaTime) override;
//
//	// Called to bind functionality to input
//	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
};
