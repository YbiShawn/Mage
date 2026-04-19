// Fill out your copyright notice in the Description page of Project Settings.


#include "Actor/WizardProjectile.h"

#include "Components/SphereComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "GameplayEffect.h"
#include "Particles/ParticleSystemComponent.h"

// Sets default values
AWizardProjectile::AWizardProjectile()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;

	CollisionComponent = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionComponent"));
	SetRootComponent(CollisionComponent);
	CollisionComponent->SetSphereRadius(16.f);
	CollisionComponent->SetCollisionProfileName(TEXT("Projectile"));

	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement"));
	ProjectileMovement->InitialSpeed = 1500.f;
	ProjectileMovement->MaxSpeed = 1500.f;
	ProjectileMovement->ProjectileGravityScale = 0.f;

	ProjectileEffect = CreateDefaultSubobject<UParticleSystemComponent>(TEXT("ProjectileEffect"));
	ProjectileEffect->SetupAttachment(CollisionComponent);

	InitialLifeSpan = 3.f;
}

// Called when the game starts or when spawned
void AWizardProjectile::BeginPlay()
{
	Super::BeginPlay();
	CollisionComponent->OnComponentHit.AddDynamic(this, &AWizardProjectile::OnProjectileHit);

	if (AActor* MyOwner = GetOwner())
	{
		CollisionComponent->IgnoreActorWhenMoving(MyOwner, true);

		if (UPrimitiveComponent* OwnerRoot = Cast<UPrimitiveComponent>(MyOwner->GetRootComponent()))
		{
			OwnerRoot->IgnoreActorWhenMoving(this, true);
		}
	}

	if (AActor* MyInstigator = GetInstigator())
	{
		CollisionComponent->IgnoreActorWhenMoving(MyInstigator, true);
	}

}

void AWizardProjectile::OnProjectileHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	if (!HasAuthority()) {
		return;
	}
	if (!OtherActor || OtherActor == GetOwner() || OtherActor == GetInstigator()) {
		return;
	}

	ApplyDamageToTarget(OtherActor);
	ExecuteImpactCue(Hit);
	Destroy();
}

void AWizardProjectile::ApplyDamageToTarget(AActor* TargetActor)
{
	if (!SourceASC || !DamageEffectClass || !TargetActor)
	{
		return;
	}

	UAbilitySystemComponent* TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(TargetActor);
	if (!TargetASC)
	{
		return;
	}

	FGameplayEffectContextHandle EffectContext = SourceASC->MakeEffectContext();
	EffectContext.AddSourceObject(this);
	EffectContext.AddInstigator(GetInstigator(), GetInstigator());

	FGameplayEffectSpecHandle SpecHandle = SourceASC->MakeOutgoingSpec(DamageEffectClass, 1.f, EffectContext);
	if (SpecHandle.IsValid())
	{
		SourceASC->ApplyGameplayEffectSpecToTarget(*SpecHandle.Data.Get(), TargetASC);
	}
}

void AWizardProjectile::ExecuteImpactCue(const FHitResult& Hit)
{
	UE_LOG(LogTemp, Warning, TEXT("ExecuteImpactCue entered"));

	UE_LOG(LogTemp, Warning, TEXT("SourceASC=%s, ImpactCueTag=%s, TagValid=%d"),
		SourceASC ? TEXT("Valid") : TEXT("Null"),
		*ImpactCueTag.ToString(),
		ImpactCueTag.IsValid() ? 1 : 0);

	if (!SourceASC || !ImpactCueTag.IsValid())
	{
		return;
	}

	FGameplayCueParameters CueParams;
	CueParams.Location = Hit.ImpactPoint;
	CueParams.Normal = Hit.ImpactNormal;
	CueParams.Instigator = GetInstigator();
	CueParams.EffectCauser = this;
	CueParams.SourceObject = this;
	CueParams.PhysicalMaterial = Hit.PhysMaterial.Get();
	CueParams.EffectContext = SourceASC->MakeEffectContext();

	UE_LOG(LogTemp, Warning, TEXT("Executing GameplayCue: %s"), *ImpactCueTag.ToString());

	SourceASC->ExecuteGameplayCue(ImpactCueTag, CueParams);
}

void AWizardProjectile::InitializeProjectile(UAbilitySystemComponent* InSourceASC, TSubclassOf<UGameplayEffect> InDamageEffectClass)
{
	SourceASC = InSourceASC;
	DamageEffectClass = InDamageEffectClass;
}


