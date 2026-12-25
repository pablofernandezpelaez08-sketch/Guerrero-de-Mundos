#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Combat/GDMCombatTypes.h"
#include "GDMCombatantComponent.generated.h"

class UGDMCombatantComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FGDMOnHealthChanged, UGDMCombatantComponent*, Combatant, float, NewHealth);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FGDMOnStaminaChanged, UGDMCombatantComponent*, Combatant, float, NewStamina);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FGDMOnActionPointsChanged, UGDMCombatantComponent*, Combatant, int32, NewActionPoints);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FGDMOnPrimordialChanged, UGDMCombatantComponent*, Combatant, int32, NewPrimordialPoints);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FGDMOnBroken, UGDMCombatantComponent*, Combatant);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FGDMOnDeath, UGDMCombatantComponent*, Combatant);

/**
 * Recursos de un combatiente (Paul o un Reflejo):
 * salud, aguante, PA (máx. 10), Barra/Puntos Primigenios (máx. 3),
 * Fractura y Recuerdos. La UI se suscribe a los delegados.
 */
UCLASS(ClassGroup = (GuerreroDeMundos), meta = (BlueprintSpawnableComponent))
class GUERRERODEMUNDOS_API UGDMCombatantComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UGDMCombatantComponent();

    virtual void BeginPlay() override;

    // --- Configuración (editable en Blueprint) ---

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combate|Salud")
    float MaxHealth = 200.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combate|Aguante")
    float MaxStamina = 100.0f;

    /** PA máximos: 10 por diseño. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combate|PA", meta = (ClampMin = "1", ClampMax = "10"))
    int32 MaxActionPoints = 10;

    /** PA al empezar el combate: 4, para que el primer turno ya decida. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combate|PA")
    int32 StartingActionPoints = 4;

    /** Carga necesaria para ganar 1 Punto Primigenio. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combate|Primigenio")
    float PrimordialBarCapacity = 100.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combate|Primigenio", meta = (ClampMin = "1", ClampMax = "3"))
    int32 MaxPrimordialPoints = 3;

    /** Curaciones limitadas por combate («Los nombres que sobreviven»). */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combate|Recuerdos")
    int32 StartingMemories = 2;

    // --- Estado (solo lectura desde Blueprint) ---

    UPROPERTY(BlueprintReadOnly, Category = "Combate|Salud")
    float Health = 200.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Combate|Aguante")
    float Stamina = 100.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Combate|PA")
    int32 ActionPoints = 4;

    UPROPERTY(BlueprintReadOnly, Category = "Combate|Primigenio")
    float PrimordialBar = 0.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Combate|Primigenio")
    int32 PrimordialPoints = 0;

    /** 0-100. Al llegar a 100, el combatiente queda quebrado. */
    UPROPERTY(BlueprintReadOnly, Category = "Combate|Fractura")
    float Fracture = 0.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Combate|Fractura")
    bool bBroken = false;

    UPROPERTY(BlueprintReadOnly, Category = "Combate|Recuerdos")
    int32 Memories = 2;

    UPROPERTY(BlueprintReadOnly, Category = "Combate")
    bool bDead = false;

    /** Forma actual de la espada (solo relevante en Paul). */
    UPROPERTY(BlueprintReadOnly, Category = "Combate")
    EGDMForm CurrentForm = EGDMForm::Plateada;

    // --- Delegados para UI / presentación ---

    UPROPERTY(BlueprintAssignable, Category = "Combate|Eventos")
    FGDMOnHealthChanged OnHealthChanged;

    UPROPERTY(BlueprintAssignable, Category = "Combate|Eventos")
    FGDMOnStaminaChanged OnStaminaChanged;

    UPROPERTY(BlueprintAssignable, Category = "Combate|Eventos")
    FGDMOnActionPointsChanged OnActionPointsChanged;

    UPROPERTY(BlueprintAssignable, Category = "Combate|Eventos")
    FGDMOnPrimordialChanged OnPrimordialPointsChanged;

    UPROPERTY(BlueprintAssignable, Category = "Combate|Eventos")
    FGDMOnBroken OnBroken;

    UPROPERTY(BlueprintAssignable, Category = "Combate|Eventos")
    FGDMOnDeath OnDeath;

    // --- API ---

    UFUNCTION(BlueprintCallable, Category = "Combate")
    void ResetForBattle();

    UFUNCTION(BlueprintPure, Category = "Combate")
    float GetHealthFraction() const { return MaxHealth > 0.0f ? Health / MaxHealth : 0.0f; }

    /** True si está en umbral de ejecución de «Nunca existió» (<= 30%). */
    UFUNCTION(BlueprintPure, Category = "Combate")
    bool IsInExecutionRange() const { return GetHealthFraction() <= 0.30f; }

    /** Aplica daño. Si está quebrado, recibe un 50% más. Devuelve el daño real. */
    UFUNCTION(BlueprintCallable, Category = "Combate")
    float ApplyDamage(float Amount);

    UFUNCTION(BlueprintCallable, Category = "Combate")
    void Heal(float Amount);

    /** Ejecución: borra al combatiente del mundo (sin número de daño). */
    UFUNCTION(BlueprintCallable, Category = "Combate")
    void Execute();

    UFUNCTION(BlueprintCallable, Category = "Combate|Aguante")
    bool SpendStamina(float Amount);

    UFUNCTION(BlueprintCallable, Category = "Combate|Aguante")
    void RestoreStamina(float Amount);

    UFUNCTION(BlueprintCallable, Category = "Combate|PA")
    bool SpendActionPoints(int32 Amount);

    UFUNCTION(BlueprintCallable, Category = "Combate|PA")
    void GainActionPoints(int32 Amount);

    /** Carga la Barra Primigenia; cada carga completa otorga 1 punto (máx. 3). */
    UFUNCTION(BlueprintCallable, Category = "Combate|Primigenio")
    void ChargePrimordialBar(float Amount);

    UFUNCTION(BlueprintCallable, Category = "Combate|Primigenio")
    bool SpendPrimordialPoints(int32 Amount);

    /** Añade Fractura; al llegar a 100 queda quebrado y se avisa con OnBroken. */
    UFUNCTION(BlueprintCallable, Category = "Combate|Fractura")
    void AddFracture(float Amount);

    UFUNCTION(BlueprintCallable, Category = "Combate|Fractura")
    void ClearBroken();

    UFUNCTION(BlueprintCallable, Category = "Combate|Recuerdos")
    bool ConsumeMemory();

    UFUNCTION(BlueprintCallable, Category = "Combate")
    void SetForm(EGDMForm NewForm) { CurrentForm = NewForm; }
};
