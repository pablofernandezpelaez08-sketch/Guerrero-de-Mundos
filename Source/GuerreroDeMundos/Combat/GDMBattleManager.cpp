#include "Combat/GDMBattleManager.h"
#include "Combat/GDMCombatantComponent.h"
#include "Characters/GDMEnemyCharacter.h"

AGDMBattleManager::AGDMBattleManager()
{
    PrimaryActorTick.bCanEverTick = true;
    BuildDefaultTechniques();
}

void AGDMBattleManager::RegisterCombatants(UGDMCombatantComponent* InPlayer, const TArray<AGDMEnemyCharacter*>& InEnemies)
{
    PlayerCombat = InPlayer;
    Enemies.Reset();
    for (AGDMEnemyCharacter* Enemy : InEnemies)
    {
        if (Enemy)
        {
            Enemies.Add(Enemy);
        }
    }
}

void AGDMBattleManager::RegisterAdditionalEnemy(AGDMEnemyCharacter* Enemy)
{
    if (Enemy && !Enemies.Contains(Enemy))
    {
        Enemies.Add(Enemy);
    }
}

TArray<UGDMCombatantComponent*> AGDMBattleManager::GetEnemyCombats() const
{
    TArray<UGDMCombatantComponent*> Result;
    for (const TObjectPtr<AGDMEnemyCharacter>& Enemy : Enemies)
    {
        if (Enemy && Enemy->Combat)
        {
            Result.Add(Enemy->Combat);
        }
    }
    return Result;
}

UGDMCombatantComponent* AGDMBattleManager::GetEnemyCombat(int32 Index) const
{
    if (Enemies.IsValidIndex(Index) && Enemies[Index])
    {
        return Enemies[Index]->Combat;
    }
    // Si el índice no vale, busca el primer enemigo vivo.
    for (const TObjectPtr<AGDMEnemyCharacter>& Enemy : Enemies)
    {
        if (Enemy && Enemy->Combat && !Enemy->Combat->bDead)
        {
            return Enemy->Combat;
        }
    }
    return nullptr;
}

bool AGDMBattleManager::AllEnemiesDead() const
{
    for (const TObjectPtr<AGDMEnemyCharacter>& Enemy : Enemies)
    {
        if (Enemy && Enemy->Combat && !Enemy->Combat->bDead)
        {
            return false;
        }
    }
    return Enemies.Num() > 0;
}

void AGDMBattleManager::SetPhase(EGDMBattlePhase NewPhase)
{
    Phase = NewPhase;
    PhaseTimer = 0.0f;
    OnPhaseChanged.Broadcast(Phase);
}

void AGDMBattleManager::AddEclipse(float Amount)
{
    Eclipse = FMath::Clamp(Eclipse + Amount, 0.0f, 100.0f);
    // La desaturación sigue al Eclipse: a 100, el mundo es ceniza.
    OnEclipseChanged.Broadcast(Eclipse, Eclipse / 100.0f);
}

float AGDMBattleManager::EclipseDamageMultiplier() const
{
    // Ambos pegan más fuerte cuanto más sube el Eclipse.
    return 1.0f + (Eclipse / 100.0f) * 0.5f;
}

float AGDMBattleManager::CurrentPerfectWindow() const
{
    // Las ventanas se acortan ligeramente con el Eclipse, sin volverse imposibles.
    return PerfectWindow * (1.0f - (Eclipse / 100.0f) * 0.25f);
}

float AGDMBattleManager::CurrentGoodWindow() const
{
    return GoodWindow * (1.0f - (Eclipse / 100.0f) * 0.2f);
}

void AGDMBattleManager::StartBattle()
{
    if (!PlayerCombat || Enemies.Num() == 0)
    {
        UE_LOG(LogTemp, Warning, TEXT("GDMBattleManager: faltan combatientes. Llama a RegisterCombatants antes de StartBattle."));
        return;
    }

    Eclipse = 0.0f;
    PerfectChain = 0;
    EnemyTurnCount = 0;
    bPrimordialWarned = false;
    bPhaseTwoTriggered = false;
    PlayerCombat->ResetForBattle();
    for (UGDMCombatantComponent* EnemyCombat : GetEnemyCombats())
    {
        EnemyCombat->ResetForBattle();
    }
    AddEclipse(5.0f);

    // Apertura: el puerto se vuelve gris, la melodía se corta
    // y el Reflejo golpea antes de tu primer turno.
    SetPhase(EGDMBattlePhase::Apertura);
    BeginEnemyFlurry();
}

void AGDMBattleManager::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    PhaseTimer += DeltaSeconds;
    InputLockout = FMath::Max(0.0f, InputLockout - DeltaSeconds);

    if (Phase == EGDMBattlePhase::RafagaEnemiga || Phase == EGDMBattlePhase::Apertura)
    {
        FlurryTime += DeltaSeconds;

        bool bAllResolved = true;
        for (FGDMFlurryHit& Hit : CurrentTechnique.Hits)
        {
            if (Hit.bResolved)
            {
                continue;
            }
            // Aviso visual/sonoro del golpe que viene (para animación en Blueprint).
            if (FlurryTime >= Hit.ImpactTime - 0.45f && FlurryTime - DeltaSeconds < Hit.ImpactTime - 0.45f)
            {
                OnEnemyHitAnim(Hit.AttackerIndex, Hit.Kind);
                if (Hit.Kind == EGDMHitKind::Primigenio)
                {
                    OnPrimordialWarning();
                }
            }
            // Si pasa la ventana buena sin input, el golpe entra entero.
            if (FlurryTime > Hit.ImpactTime + CurrentGoodWindow())
            {
                FailHit(Hit);
            }
            if (!Hit.bResolved)
            {
                bAllResolved = false;
            }
        }

        if (bAllResolved)
        {
            FinishFlurry();
        }
    }
    else if (Phase == EGDMBattlePhase::ResolviendoAccion)
    {
        // Tiempo para que la animación de la acción respire antes de la ráfaga.
        if (PhaseTimer >= 1.2f && !CheckVictoryDefeat())
        {
            BeginEnemyFlurry();
        }
    }
    else if (Phase == EGDMBattlePhase::Contraataque)
    {
        // Tras «Donde cortar» llega el turno del jugador: la cadena se premia dos veces.
        if (PhaseTimer >= 1.2f && !CheckVictoryDefeat())
        {
            BeginPlayerTurn();
        }
    }
}

void AGDMBattleManager::BeginPlayerTurn()
{
    // El aguante se recupera en parte al empezar tu turno: ritmo, no spam.
    if (PlayerCombat)
    {
        PlayerCombat->RestoreStamina(25.0f);
    }
    SetPhase(EGDMBattlePhase::TurnoJugador);
}

void AGDMBattleManager::BeginEnemyFlurry()
{
    if (AllEnemiesDead() || (PlayerCombat && PlayerCombat->bDead))
    {
        CheckVictoryDefeat();
        return;
    }

    // Enemigo quebrado: pierde su turno y la Fractura se reinicia.
    bool bAnyAbleToAct = false;
    for (UGDMCombatantComponent* EnemyCombat : GetEnemyCombats())
    {
        if (!EnemyCombat->bDead && !EnemyCombat->bBroken)
        {
            bAnyAbleToAct = true;
        }
        if (EnemyCombat->bBroken)
        {
            EnemyCombat->ClearBroken();
        }
    }
    if (!bAnyAbleToAct)
    {
        BeginPlayerTurn();
        return;
    }

    ++EnemyTurnCount;
    CurrentTechnique = PickTechnique();
    for (FGDMFlurryHit& Hit : CurrentTechnique.Hits)
    {
        Hit.bResolved = false;
    }
    FlurryTime = 0.0f;
    PerfectsThisFlurry = 0;
    HitsThisFlurry = CurrentTechnique.Hits.Num();
    OnTechniqueAnnounced.Broadcast(CurrentTechnique);

    if (Phase != EGDMBattlePhase::Apertura)
    {
        SetPhase(EGDMBattlePhase::RafagaEnemiga);
    }
}

FGDMEnemyTechnique AGDMBattleManager::PickTechnique() const
{
    // Patrones propios del primer enemigo vivo, si los tiene definidos.
    TArray<FGDMEnemyTechnique> Pool = DefaultTechniques;
    for (const TObjectPtr<AGDMEnemyCharacter>& Enemy : Enemies)
    {
        if (Enemy && Enemy->Combat && !Enemy->Combat->bDead && Enemy->Techniques.Num() > 0)
        {
            Pool = Enemy->Techniques;
            break;
        }
    }
    if (Pool.Num() == 0)
    {
        return FGDMEnemyTechnique();
    }

    // La primera «Luz negativa» llega hacia el tercer turno enemigo,
    // anunciada con antelación por la intención (ver UI/Blueprint).
    if (EnemyTurnCount >= FirstPrimordialEnemyTurn && !bPrimordialWarned)
    {
        for (const FGDMEnemyTechnique& Technique : Pool)
        {
            if (Technique.bContainsPrimordial)
            {
                return Technique;
            }
        }
    }

    TArray<FGDMEnemyTechnique> NormalPool;
    for (const FGDMEnemyTechnique& Technique : Pool)
    {
        if (!Technique.bContainsPrimordial)
        {
            NormalPool.Add(Technique);
        }
    }
    if (NormalPool.Num() == 0)
    {
        NormalPool = Pool;
    }
    return NormalPool[FMath::RandRange(0, NormalPool.Num() - 1)];
}

void AGDMBattleManager::TryParry()
{
    if ((Phase != EGDMBattlePhase::RafagaEnemiga && Phase != EGDMBattlePhase::Apertura) || !PlayerCombat || InputLockout > 0.0f)
    {
        return;
    }
    if (!PlayerCombat->SpendStamina(ParryStaminaCost))
    {
        // Sin aguante no hay parry: Paul queda expuesto.
        InputLockout = 0.4f;
        return;
    }

    // Busca el golpe sin resolver más cercano a su instante de impacto.
    FGDMFlurryHit* BestHit = nullptr;
    float BestDelta = TNumericLimits<float>::Max();
    for (FGDMFlurryHit& Hit : CurrentTechnique.Hits)
    {
        if (Hit.bResolved)
        {
            continue;
        }
        const float Delta = FMath::Abs(FlurryTime - Hit.ImpactTime);
        if (Delta < BestDelta)
        {
            BestDelta = Delta;
            BestHit = &Hit;
        }
    }

    if (!BestHit || BestDelta > CurrentGoodWindow())
    {
        // Parry al aire: castigo a machacar el botón.
        InputLockout = 0.35f;
        return;
    }
    if (BestHit->Kind == EGDMHitKind::Primigenio)
    {
        // «Luz negativa» no se para con parry normal.
        InputLockout = 0.35f;
        return;
    }

    const EGDMParryGrade Grade = (BestDelta <= CurrentPerfectWindow())
        ? EGDMParryGrade::Perfecto
        : EGDMParryGrade::Bueno;
    ResolveHit(*BestHit, Grade);
}

void AGDMBattleManager::TryDodge()
{
    if ((Phase != EGDMBattlePhase::RafagaEnemiga && Phase != EGDMBattlePhase::Apertura) || !PlayerCombat || InputLockout > 0.0f)
    {
        return;
    }
    if (!PlayerCombat->SpendStamina(DodgeStaminaCost))
    {
        InputLockout = 0.4f;
        return;
    }

    for (FGDMFlurryHit& Hit : CurrentTechnique.Hits)
    {
        if (!Hit.bResolved && FMath::Abs(FlurryTime - Hit.ImpactTime) <= CurrentGoodWindow())
        {
            if (Hit.Kind == EGDMHitKind::Primigenio)
            {
                // Ni siquiera la esquiva evita del todo la Luz negativa.
                ResolveHit(Hit, EGDMParryGrade::Fallo);
            }
            else
            {
                ResolveHit(Hit, EGDMParryGrade::Esquiva);
            }
            return;
        }
    }
    InputLockout = 0.3f;
}

void AGDMBattleManager::TryPrimordialCounter()
{
    if ((Phase != EGDMBattlePhase::RafagaEnemiga && Phase != EGDMBattlePhase::Apertura) || !PlayerCombat)
    {
        return;
    }

    for (FGDMFlurryHit& Hit : CurrentTechnique.Hits)
    {
        if (!Hit.bResolved && Hit.Kind == EGDMHitKind::Primigenio &&
            FMath::Abs(FlurryTime - Hit.ImpactTime) <= CurrentGoodWindow())
        {
            if (PlayerCombat->SpendPrimordialPoints(1))
            {
                bPrimordialWarned = true;
                ResolveHit(Hit, EGDMParryGrade::ContraataquePrimigenio);
            }
            else
            {
                // Sin puntos guardados, el golpe entra casi entero.
                FailHit(Hit);
            }
            return;
        }
    }
}

void AGDMBattleManager::ResolveHit(FGDMFlurryHit& Hit, EGDMParryGrade Grade)
{
    Hit.bResolved = true;
    const float Damage = Hit.Damage * EclipseDamageMultiplier();

    switch (Grade)
    {
    case EGDMParryGrade::Perfecto:
    {
        ++PerfectChain;
        ++PerfectsThisFlurry;
        PlayerCombat->GainActionPoints(1);
        PlayerCombat->RestoreStamina(PerfectParryStaminaRefund);
        const float Charge = PrimordialChargePerPerfect * (1.0f + PerfectChain * 0.15f)
            * (Hit.Kind == EGDMHitKind::Pesado ? 2.0f : 1.0f);
        PlayerCombat->ChargePrimordialBar(Charge);
        if (UGDMCombatantComponent* Attacker = GetEnemyCombat(Hit.AttackerIndex))
        {
            Attacker->AddFracture(Hit.Kind == EGDMHitKind::Pesado ? 14.0f : 7.0f);
        }
        AddEclipse(-1.5f); // El color vuelve un poco con cada parry perfecto.
        OnPerfectParryFX(PerfectChain);
        break;
    }
    case EGDMParryGrade::Bueno:
        PlayerCombat->ApplyDamage(Damage * 0.25f);
        break;
    case EGDMParryGrade::Esquiva:
        PlayerCombat->GainActionPoints(1);
        AddEclipse(1.0f); // Esquivar siempre hace subir el Eclipse.
        break;
    case EGDMParryGrade::ContraataquePrimigenio:
    {
        if (UGDMCombatantComponent* Attacker = GetEnemyCombat(Hit.AttackerIndex))
        {
            Attacker->ApplyDamage(90.0f * EclipseDamageMultiplier());
            Attacker->AddFracture(35.0f);
        }
        PlayerCombat->GainActionPoints(2);
        AddEclipse(-6.0f);
        OnPlayerActionAnim(TEXT("ContraataquePrimigenio"), nullptr);
        break;
    }
    case EGDMParryGrade::Fallo:
    default:
        FailHit(Hit);
        return;
    }

    OnParryResolved.Broadcast(Grade, PerfectChain);
    CheckVictoryDefeat();
}

void AGDMBattleManager::FailHit(FGDMFlurryHit& Hit)
{
    if (Hit.bResolved && Phase != EGDMBattlePhase::RafagaEnemiga && Phase != EGDMBattlePhase::Apertura)
    {
        return;
    }
    Hit.bResolved = true;
    PerfectChain = 0;
    const float Multiplier = (Hit.Kind == EGDMHitKind::Primigenio) ? 2.2f : 1.0f;
    PlayerCombat->ApplyDamage(Hit.Damage * EclipseDamageMultiplier() * Multiplier);
    AddEclipse(3.0f);
    OnParryResolved.Broadcast(EGDMParryGrade::Fallo, PerfectChain);
    CheckVictoryDefeat();
}

void AGDMBattleManager::FinishFlurry()
{
    if (Phase == EGDMBattlePhase::Victoria || Phase == EGDMBattlePhase::Derrota)
    {
        return;
    }

    // Contraataque «Donde cortar»: se gana encadenando parrys perfectos.
    if (PerfectsThisFlurry >= CounterChainThreshold && HitsThisFlurry > 0)
    {
        SetPhase(EGDMBattlePhase::Contraataque);
        const float ChainRatio = static_cast<float>(PerfectsThisFlurry) / static_cast<float>(HitsThisFlurry);
        if (UGDMCombatantComponent* Target = GetEnemyCombat(0))
        {
            Target->ApplyDamage(CounterDamage * ChainRatio * EclipseDamageMultiplier());
            Target->AddFracture(30.0f * ChainRatio);
        }
        AddEclipse(-5.0f);
        OnPlayerActionAnim(TEXT("DondeCortar"), nullptr);
        CheckVictoryDefeat();
        return;
    }

    BeginPlayerTurn();
}

bool AGDMBattleManager::UseBasicAttack(bool bQTEPerfect, int32 TargetIndex)
{
    if (Phase != EGDMBattlePhase::TurnoJugador || !PlayerCombat)
    {
        return false;
    }
    UGDMCombatantComponent* Target = GetEnemyCombat(TargetIndex);
    if (!Target)
    {
        return false;
    }
    // «Lección de Maren»: 0 PA, otorga PA. Agárrala como si fuera a dormirse.
    const float Damage = (bQTEPerfect ? 34.0f : 24.0f) * EclipseDamageMultiplier();
    Target->ApplyDamage(Damage);
    Target->AddFracture(8.0f);
    PlayerCombat->GainActionPoints(bQTEPerfect ? 2 : 1);
    PlayerCombat->ChargePrimordialBar(bQTEPerfect ? 10.0f : 5.0f);
    OnPlayerActionAnim(TEXT("LeccionDeMaren"), Target->GetOwner());
    EndPlayerAction(3.0f);
    return true;
}

bool AGDMBattleManager::ChangeSwordForm(EGDMForm NewForm)
{
    if (Phase != EGDMBattlePhase::TurnoJugador || !PlayerCombat)
    {
        return false;
    }
    // «Elección»: 1 PA. La sexta ala decide dónde cortar.
    if (!PlayerCombat->SpendActionPoints(1))
    {
        return false;
    }
    PlayerCombat->SetForm(NewForm);
    OnPlayerActionAnim(TEXT("Eleccion"), nullptr);
    // Cambiar de forma no termina el turno.
    return true;
}

bool AGDMBattleManager::UseAbility(const FGDMAbilityDef& Ability, int32 TargetIndex)
{
    if (Phase != EGDMBattlePhase::TurnoJugador || !PlayerCombat)
    {
        return false;
    }
    if (Ability.bRequiresForm && Ability.RequiredForm != PlayerCombat->CurrentForm)
    {
        return false;
    }
    if (!PlayerCombat->SpendActionPoints(Ability.ActionPointCost))
    {
        return false;
    }
    if (Ability.PrimordialPointCost > 0 && !PlayerCombat->SpendPrimordialPoints(Ability.PrimordialPointCost))
    {
        PlayerCombat->GainActionPoints(Ability.ActionPointCost); // Reembolso.
        return false;
    }

    const float Damage = Ability.Damage * EclipseDamageMultiplier();
    if (Ability.bHitsAllEnemies)
    {
        for (UGDMCombatantComponent* EnemyCombat : GetEnemyCombats())
        {
            if (!EnemyCombat->bDead)
            {
                EnemyCombat->ApplyDamage(Damage);
                EnemyCombat->AddFracture(Ability.Fracture);
            }
        }
    }
    else if (UGDMCombatantComponent* Target = GetEnemyCombat(TargetIndex))
    {
        Target->ApplyDamage(Damage);
        Target->AddFracture(Ability.Fracture);
        OnPlayerActionAnim(Ability.AbilityName, Target->GetOwner());
    }

    // Efectos especiales por nombre (equilibrio inicial, ajustar en Blueprint).
    if (Ability.AbilityName == TEXT("LaUltimaLuz"))
    {
        AddEclipse(-12.0f);
    }
    else if (Ability.AbilityName == TEXT("RutasDeLaCompasion"))
    {
        PlayerCombat->GainActionPoints(2);
    }

    EndPlayerAction(Ability.EclipseGain);
    return true;
}

bool AGDMBattleManager::UsePrimordialAttack(int32 TargetIndex)
{
    if (Phase != EGDMBattlePhase::TurnoJugador || !PlayerCombat)
    {
        return false;
    }
    UGDMCombatantComponent* Target = GetEnemyCombat(TargetIndex);
    if (!Target || !PlayerCombat->SpendPrimordialPoints(1))
    {
        return false;
    }

    FName AnimName = TEXT("Primigenio");
    float Damage = 80.0f;
    switch (PlayerCombat->CurrentForm)
    {
    case EGDMForm::Dorada:   // «La octava estrella»
        AnimName = TEXT("LaOctavaEstrella");
        Damage = 85.0f;
        Target->AddFracture(40.0f);
        PlayerCombat->RestoreStamina(50.0f);
        AddEclipse(-10.0f);
        break;
    case EGDMForm::Roja:     // «Desdén Primigenio»
        AnimName = TEXT("DesdenPrimigenio");
        Damage = 120.0f;
        AddEclipse(12.0f);
        break;
    case EGDMForm::Plateada: // «Recuerda»
        AnimName = TEXT("Recuerda");
        Damage = 70.0f;
        for (UGDMCombatantComponent* EnemyCombat : GetEnemyCombats())
        {
            if (!EnemyCombat->bDead)
            {
                EnemyCombat->AddFracture(30.0f);
            }
        }
        PlayerCombat->Heal(30.0f);
        break;
    }

    Target->ApplyDamage(Damage * EclipseDamageMultiplier());
    OnPlayerActionAnim(AnimName, Target->GetOwner());
    EndPlayerAction(6.0f);
    return true;
}

bool AGDMBattleManager::UseNuncaExistio(int32 TargetIndex)
{
    if (Phase != EGDMBattlePhase::TurnoJugador || !PlayerCombat)
    {
        return false;
    }
    UGDMCombatantComponent* Target = GetEnemyCombat(TargetIndex);
    if (!Target)
    {
        return false;
    }
    // Cuesta los 10 PA completos + 1 Punto Primigenio.
    if (PlayerCombat->ActionPoints < 10 || PlayerCombat->PrimordialPoints < 1)
    {
        return false;
    }
    PlayerCombat->SpendActionPoints(10);
    PlayerCombat->SpendPrimordialPoints(1);

    if (Target->IsInExecutionRange())
    {
        // Ejecución: desaparece del mundo. Sin número de daño.
        OnExecutionFX(Target->GetOwner());
        if (Enemies.IsValidIndex(TargetIndex) && Enemies[TargetIndex])
        {
            Enemies[TargetIndex]->OnExecutedFX();
        }
        Target->Execute();
    }
    else
    {
        // Si no ejecuta, destroza: ~40% de su salud total.
        Target->ApplyDamage(Target->MaxHealth * 0.40f * EclipseDamageMultiplier());
        Target->AddFracture(80.0f);
        OnPlayerActionAnim(TEXT("NuncaExistio"), Target->GetOwner());
    }

    EndPlayerAction(10.0f);
    return true;
}

bool AGDMBattleManager::UseNamingHeal()
{
    if (Phase != EGDMBattlePhase::TurnoJugador || !PlayerCombat)
    {
        return false;
    }
    // «Los nombres que sobreviven»: 4 PA + 1 Recuerdo.
    if (PlayerCombat->Memories <= 0 || !PlayerCombat->SpendActionPoints(4))
    {
        return false;
    }
    PlayerCombat->ConsumeMemory();
    PlayerCombat->Heal(70.0f);
    PlayerCombat->ChargePrimordialBar(12.0f);
    AddEclipse(-8.0f);
    OnPlayerActionAnim(TEXT("LosNombresQueSobreviven"), nullptr);
    EndPlayerAction(2.0f);
    return true;
}

void AGDMBattleManager::EndPlayerAction(float EclipseGain)
{
    AddEclipse(EclipseGain);

    // Fase 2: al bajar del 50%, el Reflejo se divide en dos (1 vs 2).
    if (!bPhaseTwoTriggered)
    {
        for (UGDMCombatantComponent* EnemyCombat : GetEnemyCombats())
        {
            if (!EnemyCombat->bDead && EnemyCombat->GetHealthFraction() <= 0.5f && Enemies.Num() < 2)
            {
                bPhaseTwoTriggered = true;
                OnEnemySplitRequested();
                break;
            }
        }
    }

    if (CheckVictoryDefeat())
    {
        return;
    }
    SetPhase(EGDMBattlePhase::ResolviendoAccion);
}

bool AGDMBattleManager::CheckVictoryDefeat()
{
    if (PlayerCombat && PlayerCombat->bDead)
    {
        if (Phase != EGDMBattlePhase::Derrota)
        {
            SetPhase(EGDMBattlePhase::Derrota);
            AddEclipse(100.0f);
            OnDefeatFX(FText::FromString(TEXT("El tercer golpe siempre espera.")));
        }
        return true;
    }
    if (AllEnemiesDead())
    {
        if (Phase != EGDMBattlePhase::Victoria)
        {
            SetPhase(EGDMBattlePhase::Victoria);
            AddEclipse(-100.0f); // El color vuelve.
            OnVictoryFX();
        }
        return true;
    }
    return false;
}

void AGDMBattleManager::BuildDefaultTechniques()
{
    auto MakeHit = [](float Time, float Damage, EGDMHitKind Kind = EGDMHitKind::Normal, int32 Attacker = 0)
    {
        FGDMFlurryHit Hit;
        Hit.ImpactTime = Time;
        Hit.Damage = Damage;
        Hit.Kind = Kind;
        Hit.AttackerIndex = Attacker;
        return Hit;
    };

    // «La melodía se corta»: rápido, rápido, pausa, pesado.
    FGDMEnemyTechnique Melodia;
    Melodia.TechniqueName = TEXT("La melodía se corta");
    Melodia.RhythmLabel = FText::FromString(TEXT("●●○●●"));
    Melodia.Hits = {
        MakeHit(0.80f, 12.0f),
        MakeHit(1.15f, 12.0f),
        MakeHit(1.95f, 14.0f),
        MakeHit(2.30f, 12.0f),
        MakeHit(3.00f, 22.0f, EGDMHitKind::Pesado)
    };
    DefaultTechniques.Add(Melodia);

    // «Hilo en la muñeca equivocada»: fintas que cazan el parry anticipado.
    FGDMEnemyTechnique Hilo;
    Hilo.TechniqueName = TEXT("Hilo en la muñeca equivocada");
    Hilo.RhythmLabel = FText::FromString(TEXT("○●●○●●"));
    Hilo.Hits = {
        MakeHit(1.10f, 13.0f, EGDMHitKind::Finta),
        MakeHit(1.55f, 13.0f),
        MakeHit(1.90f, 13.0f),
        MakeHit(2.80f, 15.0f, EGDMHitKind::Finta),
        MakeHit(3.20f, 13.0f),
        MakeHit(3.90f, 24.0f, EGDMHitKind::Pesado)
    };
    DefaultTechniques.Add(Hilo);

    // «Nunca existió» (la caja vacía): ráfaga larga de 8 golpes.
    FGDMEnemyTechnique Caja;
    Caja.TechniqueName = TEXT("Nunca existió");
    Caja.RhythmLabel = FText::FromString(TEXT("●●●○●●●●"));
    Caja.Hits = {
        MakeHit(0.70f, 11.0f),
        MakeHit(1.00f, 11.0f),
        MakeHit(1.30f, 11.0f),
        MakeHit(2.00f, 14.0f),
        MakeHit(2.35f, 11.0f),
        MakeHit(2.70f, 11.0f),
        MakeHit(3.05f, 11.0f),
        MakeHit(3.80f, 26.0f, EGDMHitKind::Pesado)
    };
    DefaultTechniques.Add(Caja);

    // «Luz negativa»: golpes normales y un Primigenio que exige respuesta.
    FGDMEnemyTechnique Luz;
    Luz.TechniqueName = TEXT("Luz negativa");
    Luz.RhythmLabel = FText::FromString(TEXT("●●◆"));
    Luz.bContainsPrimordial = true;
    Luz.Hits = {
        MakeHit(0.85f, 13.0f),
        MakeHit(1.25f, 13.0f),
        MakeHit(2.40f, 45.0f, EGDMHitKind::Primigenio)
    };
    DefaultTechniques.Add(Luz);
}
