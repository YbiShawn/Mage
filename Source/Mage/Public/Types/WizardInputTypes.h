#pragma once

#include "CoreMinimal.h"
#include "WizardInputTypes.generated.h"

UENUM(BlueprintType)
enum class EWizardAbilityInputID : uint8
{
    None        UMETA(DisplayName = "None"),
    Confirm     UMETA(DisplayName = "Confirm"),
    Cancel      UMETA(DisplayName = "Cancel"),
    Fireball    UMETA(DisplayName = "Fireball"),
    AOEBlast    UMETA(DisplayName = "AOEBlast"),
    Shield      UMETA(DisplayName = "Shield"),
    Run      UMETA(DisplayName = "Run"),
    Blink       UMETA(DisplayName = "Blink")
};