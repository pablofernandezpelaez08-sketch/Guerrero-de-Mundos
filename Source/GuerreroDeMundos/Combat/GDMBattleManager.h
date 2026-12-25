#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Combat/GDMCombatTypes.h"
#include "GDMBattleManager.generated.h"

class UGDMCombatantComponent;
class AGDMEnemyCharacter;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FGDMOnPhaseChanged, EGDMBattlePhase, NewPhase);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FGDMOnEclipseChanged, float, Eclipse, float, Desaturation);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FGDMOnParryResolved, EGDMParryGrade, Grade, int32, Chain);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FGDMOnTechniqueAnnounced, FGDMEnemyTechnique, Technique);

/**
 * Orquesta el duelo Paul contra su Reflejo.
 *
 * Reglas que implementa (docs/diseno-combate.md):
 * - Apertura con ráfaga antes del primer turno del jugador.
 * - Ráfagas enemigas de 5-9 golpes juzgadas por ventana de parry.
 * - Cadena de parrys perfectos -> PA, Barra Primigenia y contraataque.
 * - Aguante soulslike: machacar el botón lo vacía y deja quebrado.
 * - «Luz negativa» solo se responde con Contraataque Primigenio.
 * - «Nunca existió»: 10 PA + 1 Primigenio; ejecuta al <=30% o hace ~40%.
 * - Eclipse creciente que desatura la escena (vía delegado para el postproceso).
 *
 * La presentación (animaciones, cámara, sonido, VFX) se hace en Blueprint
 * respondiendo a los eventos BlueprintImplementable de esta clase.
 */
UCLASS(Blueprintable)
class GUERRERODEMUNDOS_API AGDMBattleManager : public AActor
{
    GENERATED_BODY()

public:
    AGDMBattleManager();

    virtual void Tick(float DeltaSeconds) override;

    // --- Ajustes de equilibrio (editables en Blueprint) ---

    /** Ventana del parry perfecto, en segundos a cada lado del impacto. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combate|Parry")
    float PerfectWindow = 0.12f;

    /** Ventana del parry bueno / esquiva. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combate|Parry")
    float GoodWindow = 0.28f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combate|Aguante")
    float ParryStaminaCost = 12.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combate|Aguante")
    float DodgeStaminaCost = 20.0f;

    /** Aguante que devuelve un parry perfecto. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combate|Aguante")
    float PerfectParryStaminaRefund = 18.0f;

    /** Carga de Barra Primigenia por parry perfecto (crece con la cadena). */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combate|Primigenio")
    float PrimordialChargePerPerfect = 16.0f;

    /** Cadena mínima de parrys perfectos para desbloquear «Donde cortar». */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combate|Contraataque")
    int32 CounterChainThreshold = 4;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combate|Contraataque")
    float CounterDamage = 70.0f;

    /** Turno enemigo en el que llega la primera «Luz negativa». */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combate|Primigenio")
    int32 FirstPrimordialEnemyTurn = 3;

    /** Patrones por defecto si el enemigo no define los suyos. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combate|Enemigo")
    TArray<FGDMEnemyTechnique> DefaultTechniques;

    // --- Estado ---

    UPROPERTY(BlueprintReadOnly, Category = "Combate")
    EGDMBattlePhase Phase = EGDMBattlePhase::EsperandoInicio;

    /** 0-100. Sube con cada acción; desatura la escena y acorta ventanas. */
    UPROPERTY(BlueprintReadOnly, Category = "Combate|Eclipse")
    float Eclipse = 0.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Combate")
    int32 PerfectChain = 0;

    UPROPERTY(BlueprintReadOnly, Category = "Combate")
    int32 EnemyTurnCount = 0;

    UPROPERTY(BlueprintReadOnly, Category = "Combate")
    FGDMEnemyTechnique CurrentTechnique;

    // --- Delegados ---

    UPROPERTY(BlueprintAssignable, Category = "Combate|Eventos")
    FGDMOnPhaseChanged OnPhaseChanged;

    /** Eclipse 0-100 y desaturación 0-1 para el material de postproceso. */
    UPROPERTY(BlueprintAssignable, Category = "Combate|Eventos")
    FGDMOnEclipseChanged OnEclipseChanged;

    UPROPERTY(BlueprintAssignable, Category = "Combate|Eventos")
    FGDMOnParryResolved OnParryResolved;

    UPROPERTY(BlueprintAssignable, Category = "Combate|Eventos")
    FGDMOnTechniqueAnnounced OnTechniqueAnnounced;

    // --- API ---

    /** Registra a Paul y a los Reflejos. Llamar desde el nivel/GameMode. */
    UFUNCTION(BlueprintCallable, Category = "Combate")
    void RegisterCombatants(UGDMCombatantComponent* InPlayer, const TArray<AGDMEnemyCharacter*>& InEnemies);

    /** Añade un segundo Reflejo en la fase 2 (1 vs 2). */
    UFUNCTION(BlueprintCallable, Category = "Combate")
    void RegisterAdditionalEnemy(AGDMEnemyCharacter* Enemy);

    /** Empieza el duelo con la ráfaga de apertura. */
    UFUNCTION(BlueprintCallable, Category = "Combate")
    void StartBattle();

    // Input defensivo (lo llaman GDMCharacter o la UI).
    UFUNCTION(BlueprintCallable, Category = "Combate|Defensa")
    void TryParry();

    UFUNCTION(BlueprintCallable, Category = "Combate|Defensa")
    void TryDodge();

    /** Respuesta a «Luz negativa»: gasta 1 Punto Primigenio si acierta la ventana. */
    UFUNCTION(BlueprintCallable, Category = "Combate|Defensa")
    void TryPrimordialCounter();

    // Acciones del turno del jugador. Devuelven false si no se pueden pagar/hacer.
    UFUNCTION(BlueprintCallable, Category = "Combate|Acciones")
    bool UseBasicAttack(bool bQTEPerfect, int32 TargetIndex = 0);

    UFUNCTION(BlueprintCallable, Category = "Combate|Acciones")
    bool ChangeSwordForm(EGDMForm NewForm);

    UFUNCTION(BlueprintCallable, Category = "Combate|Acciones")
    bool UseAbility(const FGDMAbilityDef& Ability, int32 TargetIndex = 0);

    /** Primigenio según la forma actual. Cuesta 1 Punto Primigenio. */
    UFUNCTION(BlueprintCallable, Category = "Combate|Acciones")
    bool UsePrimordialAttack(int32 TargetIndex = 0);

    /** «Nunca existió»: 10 PA + 1 Primigenio. Ejecuta al <=30% o hace ~40%. */
    UFUNCTION(BlueprintCallable, Category = "Combate|Acciones")
    bool UseNuncaExistio(int32 TargetIndex = 0);

    /** «Los nombres que sobreviven»: 4 PA + 1 Recuerdo. */
    UFUNCTION(BlueprintCallable, Category = "Combate|Acciones")
    bool UseNamingHeal();

    UFUNCTION(BlueprintPure, Category = "Combate")
    UGDMCombatantComponent* GetPlayerCombat() const { return PlayerCombat; }

    UFUNCTION(BlueprintPure, Category = "Combate")
    TArray<UGDMCombatantComponent*> GetEnemyCombats() const;

protected:
    // --- Eventos de presentación para Blueprint ---

    UFUNCTION(BlueprintImplementableEvent, Category = "Combate|Presentación")
    void OnPlayerActionAnim(FName ActionName, AActor* Target);

    UFUNCTION(BlueprintImplementableEvent, Category = "Combate|Presentación")
    void OnEnemyHitAnim(int32 AttackerIndex, EGDMHitKind Kind);

    UFUNCTION(BlueprintImplementableEvent, Category = "Combate|Presentación")
    void OnPerfectParryFX(int32 Chain);

    UFUNCTION(BlueprintImplementableEvent, Category = "Combate|Presentación")
    void OnPrimordialWarning();

    UFUNCTION(BlueprintImplementableEvent, Category = "Combate|Presentación")
    void OnExecutionFX(AActor* Target);

    /** El Reflejo debe dividirse en dos: Blueprint spawnea y registra el segundo. */
    UFUNCTION(BlueprintImplementableEvent, Category = "Combate|Presentación")
    void OnEnemySplitRequested();

    UFUNCTION(BlueprintImplementableEvent, Category = "Combate|Presentación")
    void OnVictoryFX();

    /** «EL COLOR SE APAGA» + frase críptica según la causa. */
    UFUNCTION(BlueprintImplementableEvent, Category = "Combate|Presentación")
    void OnDefeatFX(const FText& CrypticHint);

private:
    UPROPERTY()
    TObjectPtr<UGDMCombatantComponent> PlayerCombat;

    UPROPERTY()
    TArray<TObjectPtr<AGDMEnemyCharacter>> Enemies;

    float FlurryTime = 0.0f;
    float PhaseTimer = 0.0f;
    float InputLockout = 0.0f;
    bool bPrimordialWarned = false;
    bool bPhaseTwoTriggered = false;
    int32 PerfectsThisFlurry = 0;
    int32 HitsThisFlurry = 0;

    void SetPhase(EGDMBattlePhase NewPhase);
    void AddEclipse(float Amount);
    float EclipseDamageMultiplier() const;
    float CurrentPerfectWindow() const;
    float CurrentGoodWindow() const;

    void BeginPlayerTurn();
    void BeginEnemyFlurry();
    FGDMEnemyTechnique PickTechnique() const;
    void ResolveHit(FGDMFlurryHit& Hit, EGDMParryGrade Grade);
    void FailHit(FGDMFlurryHit& Hit);
    void FinishFlurry();
    void EndPlayerAction(float EclipseGain);
    UGDMCombatantComponent* GetEnemyCombat(int32 Index) const;
    bool AllEnemiesDead() const;
    /** Devuelve true si el duelo ha terminado (victoria o derrota). */
    bool CheckVictoryDefeat();
    void BuildDefaultTechniques();
};
