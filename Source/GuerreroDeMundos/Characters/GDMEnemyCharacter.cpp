#include "Characters/GDMEnemyCharacter.h"
#include "Combat/GDMCombatantComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

AGDMEnemyCharacter::AGDMEnemyCharacter()
{
    PrimaryActorTick.bCanEverTick = false;

    Combat = CreateDefaultSubobject<UGDMCombatantComponent>(TEXT("Combat"));
    // El Reflejo aguanta más que Paul: el duelo dura minutos, no segundos.
    Combat->MaxHealth = 600.0f;
    Combat->StartingMemories = 0;

    DisplayName = FText::FromString(TEXT("El Reflejo"));

    // En combate por turnos el enemigo no se mueve libremente:
    // se recoloca por animación/root motion según la técnica.
    GetCharacterMovement()->bOrientRotationToMovement = false;
    AutoPossessAI = EAutoPossessAI::Disabled;
}
