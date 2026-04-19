// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/WizardPlayerController.h"

#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "InputActionValue.h"

#include "Character/WizardCharacterBase.h"

void AWizardPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (ULocalPlayer* LocalPlayer = GetLocalPlayer()) {
		if (UEnhancedInputLocalPlayerSubsystem* InputSubsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>()) {
			if (DefaultMappingContext)
			{
				InputSubsystem->AddMappingContext(DefaultMappingContext, 0);
			}
		}
	}


    bShowMouseCursor = false;
    SetInputMode(FInputModeGameOnly());
    SetIgnoreLookInput(false);
}

void AWizardPlayerController::SetupInputComponent()
{
    Super::SetupInputComponent();

    UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(InputComponent);
    if (!EIC)
    {
        return;
    }

    if (MoveAction)
    {
        EIC->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AWizardPlayerController::Input_Move);
    }

    if (LookAction)
    {
        EIC->BindAction(LookAction, ETriggerEvent::Triggered, this, &AWizardPlayerController::Input_Look);
    }

    if (FireballAction)
    {
        EIC->BindAction(FireballAction, ETriggerEvent::Started, this, &AWizardPlayerController::Input_FireballPressed);
        EIC->BindAction(FireballAction, ETriggerEvent::Completed, this, &AWizardPlayerController::Input_FireballReleased);
    }

    if (AOEAction)
    {
        EIC->BindAction(AOEAction, ETriggerEvent::Started, this, &AWizardPlayerController::Input_AOEPressed);
        EIC->BindAction(AOEAction, ETriggerEvent::Completed, this, &AWizardPlayerController::Input_AOEReleased);
    }

    if (ShieldAction)
    {
        EIC->BindAction(ShieldAction, ETriggerEvent::Started, this, &AWizardPlayerController::Input_ShieldPressed);
        EIC->BindAction(ShieldAction, ETriggerEvent::Completed, this, &AWizardPlayerController::Input_ShieldReleased);
    }

    if (RunAction)
    {
        EIC->BindAction(RunAction, ETriggerEvent::Started, this, &AWizardPlayerController::Input_RunPressed);
        EIC->BindAction(RunAction, ETriggerEvent::Completed, this, &AWizardPlayerController::Input_RunReleased);
    }

    if (BlinkAction)
    {
        EIC->BindAction(BlinkAction, ETriggerEvent::Started, this, &AWizardPlayerController::Input_BlinkPressed);
        EIC->BindAction(BlinkAction, ETriggerEvent::Completed, this, &AWizardPlayerController::Input_BlinkReleased);
    }
}

void AWizardPlayerController::Input_Move(const FInputActionValue& Value)
{
    if (AWizardCharacterBase* WizardCharacter = GetWizardCharacter()) {
        WizardCharacter->Move(Value);
     }
}

void AWizardPlayerController::Input_Look(const FInputActionValue& Value)
{
    if (AWizardCharacterBase* WizardCharacter = GetWizardCharacter())
    {
        WizardCharacter->Look(Value);
    }
}

void AWizardPlayerController::Input_FireballPressed()
{
    UE_LOG(LogTemp, Warning, TEXT("Input Fireball!!!"));
    if (AWizardCharacterBase* WizardCharacter = GetWizardCharacter())
    {
        WizardCharacter->AbilityInputPressed(EWizardAbilityInputID::Fireball);
    }
}

void AWizardPlayerController::Input_FireballReleased()
{
    if (AWizardCharacterBase* WizardCharacter = GetWizardCharacter())
    {
        WizardCharacter->AbilityInputReleased(EWizardAbilityInputID::Fireball);
    }
}

void AWizardPlayerController::Input_AOEPressed()
{
    if (AWizardCharacterBase* WizardCharacter = GetWizardCharacter())
    {
        WizardCharacter->AbilityInputPressed(EWizardAbilityInputID::AOEBlast);
    }
}

void AWizardPlayerController::Input_AOEReleased()
{
    if (AWizardCharacterBase* WizardCharacter = GetWizardCharacter()) {
        WizardCharacter->AbilityInputReleased(EWizardAbilityInputID::AOEBlast);
    }
}

void AWizardPlayerController::Input_ShieldPressed()
{
    if (AWizardCharacterBase* WizardCharacter = GetWizardCharacter())
    {
        WizardCharacter->AbilityInputPressed(EWizardAbilityInputID::Shield);
    }
}

void AWizardPlayerController::Input_ShieldReleased()
{
    if (AWizardCharacterBase* WizardCharacter = GetWizardCharacter())
    {
        WizardCharacter->AbilityInputReleased(EWizardAbilityInputID::Shield);
    }
}

void AWizardPlayerController::Input_RunPressed()
{
    if (AWizardCharacterBase* WizardCharacter = GetWizardCharacter())
    {
        WizardCharacter->SetRunning(true);
        WizardCharacter->ServerSetRunning(true);  // 通知服务器
    }
}

void AWizardPlayerController::Input_RunReleased()
{
    if (AWizardCharacterBase* WizardCharacter = GetWizardCharacter())
    {
        WizardCharacter->SetRunning(false);
        WizardCharacter->ServerSetRunning(false);
    }
}

void AWizardPlayerController::Input_BlinkPressed()
{
    if (AWizardCharacterBase* WizardCharacter = GetWizardCharacter())
    {
        WizardCharacter->AbilityInputPressed(EWizardAbilityInputID::Blink);
    }
}

void AWizardPlayerController::Input_BlinkReleased()
{
}

AWizardCharacterBase* AWizardPlayerController::GetWizardCharacter() const
{
	return Cast<AWizardCharacterBase>(GetPawn());
}
