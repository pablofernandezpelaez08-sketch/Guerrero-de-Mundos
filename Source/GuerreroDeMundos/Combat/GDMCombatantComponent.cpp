#include "Combat/GDMCombatantComponent.h"

UGDMCombatantComponent::UGDMCombatantComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void UGDMCombatantComponent::BeginPlay()
{
    Super::BeginPlay();
    ResetForBattle();
}

void UGDMCombatantComponent::ResetForBattle()
{
    Health = MaxHealth;
    Stamina = MaxStamina;
    ActionPoints = FMath::Clamp(StartingActionPoints, 0, MaxActionPoints);
    PrimordialBar = 0.0f;
    PrimordialPoints = 0;
    Fracture = 0.0f;
    bBroken = false;
    Memories = StartingMemories;
    bDead = false;

    OnHealthChanged.Broadcast(this, Health);
    OnStaminaChanged.Broadcast(this, Stamina);
    OnActionPointsChanged.Broadcast(this, ActionPoints);
    OnPrimordialPointsChanged.Broadcast(this, PrimordialPoints);
}

float UGDMCombatantComponent::ApplyDamage(float Amount)
{
    if (bDead || Amount <= 0.0f)
    {
        return 0.0f;
    }

    const float RealDamage = bBroken ? Amount * 1.5f : Amount;
    Health = FMath::Max(0.0f, Health - RealDamage);
    OnHealthChanged.Broadcast(this, Health);

    if (Health <= 0.0f)
    {
        bDead = true;
        OnDeath.Broadcast(this);
    }
    return RealDamage;
}

void UGDMCombatantComponent::Heal(float Amount)
{
    if (bDead || Amount <= 0.0f)
    {
        return;
    }
    Health = FMath::Min(MaxHealth, Health + Amount);
    OnHealthChanged.Broadcast(this, Health);
}

void UGDMCombatantComponent::Execute()
{
    if (bDead)
    {
        return;
    }
    // «Nunca existió»: sin daño, sin sangre. Solo ausencia.
    Health = 0.0f;
    bDead = true;
    OnHealthChanged.Broadcast(this, Health);
    OnDeath.Broadcast(this);
}

bool UGDMCombatantComponent::SpendStamina(float Amount)
{
    if (Stamina < Amount)
    {
        return false;
    }
    Stamina -= Amount;
    OnStaminaChanged.Broadcast(this, Stamina);
    return true;
}

void UGDMCombatantComponent::RestoreStamina(float Amount)
{
    Stamina = FMath::Min(MaxStamina, Stamina + Amount);
    OnStaminaChanged.Broadcast(this, Stamina);
}

bool UGDMCombatantComponent::SpendActionPoints(int32 Amount)
{
    if (ActionPoints < Amount)
    {
        return false;
    }
    ActionPoints -= Amount;
    OnActionPointsChanged.Broadcast(this, ActionPoints);
    return true;
}

void UGDMCombatantComponent::GainActionPoints(int32 Amount)
{
    ActionPoints = FMath::Clamp(ActionPoints + Amount, 0, MaxActionPoints);
    OnActionPointsChanged.Broadcast(this, ActionPoints);
}

void UGDMCombatantComponent::ChargePrimordialBar(float Amount)
{
    if (Amount <= 0.0f || PrimordialPoints >= MaxPrimordialPoints)
    {
        // Al máximo la barra deja de cargar: acumular sin gastar tiene coste.
        return;
    }

    PrimordialBar += Amount;
    while (PrimordialBar >= PrimordialBarCapacity && PrimordialPoints < MaxPrimordialPoints)
    {
        PrimordialBar -= PrimordialBarCapacity;
        ++PrimordialPoints;
        OnPrimordialPointsChanged.Broadcast(this, PrimordialPoints);
    }
    if (PrimordialPoints >= MaxPrimordialPoints)
    {
        PrimordialBar = 0.0f;
    }
}

bool UGDMCombatantComponent::SpendPrimordialPoints(int32 Amount)
{
    if (PrimordialPoints < Amount)
    {
        return false;
    }
    PrimordialPoints -= Amount;
    OnPrimordialPointsChanged.Broadcast(this, PrimordialPoints);
    return true;
}

void UGDMCombatantComponent::AddFracture(float Amount)
{
    if (bDead || bBroken || Amount <= 0.0f)
    {
        return;
    }
    Fracture = FMath::Min(100.0f, Fracture + Amount);
    if (Fracture >= 100.0f)
    {
        bBroken = true;
        OnBroken.Broadcast(this);
    }
}

void UGDMCombatantComponent::ClearBroken()
{
    bBroken = false;
    Fracture = 0.0f;
}

bool UGDMCombatantComponent::ConsumeMemory()
{
    if (Memories <= 0)
    {
        return false;
    }
    --Memories;
    return true;
}
