// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/WizardCharacterBase.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Player/WizardPlayerState.h"
#include "AbilitySystem/WizardAbilitySystemComponent.h"
#include <Net/UnrealNetwork.h>
#include "Player/WizardPlayerController.h"
#include "AbilitySystem/WizardAttributeSet.h"

#include "EnhancedInputComponent.h"
#include "InputActionValue.h"
#include <AbilitySystem/Abilities/GA_WizardGameplayAbility.h>
#include <UI/HUD/WizardHUD.h>

// Sets default values
AWizardCharacterBase::AWizardCharacterBase()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(GetRootComponent());
	CameraBoom->TargetArmLength = 600.f;
	CameraBoom->bUsePawnControlRotation = true;

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	SpellSpawnPoint = CreateDefaultSubobject<USceneComponent>(TEXT("SpellSpawnPoint"));
	SpellSpawnPoint->SetupAttachment(GetMesh(),TEXT("WeaponSocket"));

	EffectAttachComponent = CreateDefaultSubobject<USceneComponent>(TEXT("EffectAttachComponent"));
	EffectAttachComponent->SetupAttachment(GetRootComponent());

	Weapon = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Weapon"));
	Weapon->SetupAttachment(GetMesh(), TEXT("WeaponSocket"));
	Weapon->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Weapon->SetGenerateOverlapEvents(false);

	GetCharacterMovement()->MaxWalkSpeed = BaseWalkSpeed;
	bUseControllerRotationPitch = false;
	bUseControllerRotationRoll = false;
	bUseControllerRotationYaw = false;

	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 720.f, 0.f);
}

void AWizardCharacterBase::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	InitializeAbilityActorInfo();
	GrantDefaultAbilities();
	ApplyDefaultAttributes();
}

void AWizardCharacterBase::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();
	InitializeAbilityActorInfo();
}

// Called when the game starts or when spawned
void AWizardCharacterBase::BeginPlay()
{
	Super::BeginPlay();
	GetCharacterMovement()->MaxWalkSpeed = BaseWalkSpeed;
}

void AWizardCharacterBase::InitializeAbilityActorInfo()
{
	CachedWizardPlayerState = GetPlayerState<AWizardPlayerState>();
	check(CachedWizardPlayerState);
	CachedASC = CachedWizardPlayerState->GetWizardASC();
	CachedAttributeSet = CachedWizardPlayerState->GetWizardAttributeSet();

	if (CachedASC) {
		CachedASC->InitAbilityActorInfo(CachedWizardPlayerState, this);
	}

	if (AWizardPlayerController* WizardPlayerController = Cast<AWizardPlayerController>(GetController())) {
		if (AWizardHUD* WizardHUD = Cast<AWizardHUD>(WizardPlayerController->GetHUD())) {
			WizardHUD->InitOverlay(WizardPlayerController, CachedWizardPlayerState, CachedASC, CachedAttributeSet);
		}
	}

}

void AWizardCharacterBase::GrantDefaultAbilities()
{
	if (!HasAuthority()) {
		return;
	}
	if (!CachedASC) {
		return;
	}

	for (const TSubclassOf<UGameplayAbility>& AbilityClass : DefaultAbilities)
	{
		if (!AbilityClass)
		{
			continue;
		}

		//CachedASC->GiveAbility(FGameplayAbilitySpec(AbilityClass, 1, INDEX_NONE, this));
		const UGA_WizardGameplayAbility* DefaultAbility =
			AbilityClass->GetDefaultObject<UGA_WizardGameplayAbility>();

		if (!DefaultAbility)
		{
			continue;
		}

		const int32 InputID = static_cast<int32>(DefaultAbility->AbilityInputID);

		CachedASC->GiveAbility(FGameplayAbilitySpec(AbilityClass, 1, InputID, this));
	}
}

void AWizardCharacterBase::ApplyDefaultAttributes()
{
	if (!HasAuthority())
	{
		return;
	}

	if (!CachedASC || !DefaultAttributesEffect)
	{
		return;
	}

	FGameplayEffectContextHandle ContextHandle = CachedASC->MakeEffectContext();
	ContextHandle.AddSourceObject(this);

	FGameplayEffectSpecHandle SpecHandle = CachedASC->MakeOutgoingSpec(DefaultAttributesEffect, 1.f, ContextHandle);
	if (SpecHandle.IsValid())
	{
		CachedASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
	}
}

void AWizardCharacterBase::Move(const FInputActionValue& Value)
{
	if (bDead) {
		return;
	}

	const FVector2D InputVector = Value.Get<FVector2D>();
	const FRotator Rotation = Controller ? Controller->GetControlRotation() : FRotator::ZeroRotator;
	const FRotator YawRotation(0.f, Rotation.Yaw, 0.f);

	const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	AddMovementInput(ForwardDirection, InputVector.Y);
	AddMovementInput(RightDirection, InputVector.X);
}

void AWizardCharacterBase::Look(const FInputActionValue& Value)
{
	const FVector2D InputVector = Value.Get<FVector2D>();

	AddControllerYawInput(InputVector.X);
	AddControllerPitchInput(InputVector.Y);
	
}

void AWizardCharacterBase::AbilityInputPressed(EWizardAbilityInputID InputID)
{
	if (!CachedASC || bDead)
	{
		return;
	}

	const int32 AbilityInput = static_cast<int32>(InputID);

	for (FGameplayAbilitySpec& Spec : CachedASC->GetActivatableAbilities())
	{
		if (Spec.InputID == AbilityInput)
		{
			CachedASC->AbilitySpecInputPressed(Spec);
			if (!Spec.IsActive())
			{
				CachedASC->TryActivateAbility(Spec.Handle);
			}
		}
	}
}

void AWizardCharacterBase::AbilityInputReleased(EWizardAbilityInputID InputID)
{
	if (!CachedASC || bDead)
	{
		return;
	}

	const int32 AbilityInput = static_cast<int32>(InputID);

	for (FGameplayAbilitySpec& Spec : CachedASC->GetActivatableAbilities())
	{
		if (Spec.InputID == AbilityInput)
		{
			CachedASC->AbilitySpecInputReleased(Spec);
		}
	}
}


// Called to bind functionality to input
void AWizardCharacterBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void AWizardCharacterBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(AWizardCharacterBase, bDead);
	DOREPLIFETIME(AWizardCharacterBase, bRunning);
}

UAbilitySystemComponent* AWizardCharacterBase::GetAbilitySystemComponent() const
{
	return CachedASC;
}

UWizardAbilitySystemComponent* AWizardCharacterBase::GetWizardASC() const
{
	return CachedASC;;
}

UWizardAttributeSet* AWizardCharacterBase::GetWizardAttributeSet() const
{
	return CachedAttributeSet;
}

FVector AWizardCharacterBase::GetSpellSpawnLocation() const
{
	if (SpellSpawnPoint)
	{
		return SpellSpawnPoint->GetComponentLocation() + GetActorForwardVector() * 20.f;
	}

	return GetActorLocation() + GetActorForwardVector() * 20.f + FVector(0.f, 0.f, 50.f);
}

FRotator AWizardCharacterBase::GetSpellSpawnRotation() const
{
	return GetActorRotation();
}

USceneComponent* AWizardCharacterBase::GetEffectAttachComponent() const
{
	return EffectAttachComponent;
}

void AWizardCharacterBase::HandleDeath(AActor* KillerActor)
{
	if (bDead)
	{
		return;
	}
	bDead = true;
	MulticastHandleDeath();

	DisableInput(nullptr);
	GetCharacterMovement()->DisableMovement();
}

void AWizardCharacterBase::MulticastHandleDeath_Implementation()
{
	if (DeathMontage)
	{
		PlayAnimMontage(DeathMontage);
	}

	BP_OnDeath();
}

void AWizardCharacterBase::HandleRespawn()
{
	bDead = false;
	GetCharacterMovement()->SetMovementMode(EMovementMode::MOVE_Walking);
	BP_OnRespawn();
}

void AWizardCharacterBase::HandleHitReact(AActor* DamageCauser)
{
	if (bDead)
	{
		return;
	}

	MulticastHandleHitReact();
}

void AWizardCharacterBase::MulticastHandleHitReact_Implementation()
{
	if (bDead)
	{
		return;
	}

	if (HitReactMontage)
	{
		PlayAnimMontage(HitReactMontage);
	}
}

void AWizardCharacterBase::SetRunning(bool bNewRunning)
{
	bRunning = bNewRunning;;
	GetCharacterMovement()->MaxWalkSpeed = bNewRunning? RunSpeed : BaseWalkSpeed;
}

void AWizardCharacterBase::ServerSetRunning_Implementation(bool bNewRunning)
{
	SetRunning(bNewRunning);
}

