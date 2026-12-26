#pragma once

#include "CoreMinimal.h"
#include "GDMCombatTypes.generated.h"

/** Las tres formas del Filo del Desdén. */
UENUM(BlueprintType)
enum class EGDMForm : uint8
{
    Dorada   UMETA(DisplayName = "Dorada (voluntad/esperanza)"),
    Roja     UMETA(DisplayName = "Roja (rabia/desdén)"),
    Plateada UMETA(DisplayName = "Plateada (memoria/compasión)")
};

/** Fases del duelo que orquesta el BattleManager. */
UENUM(BlueprintType)
enum class EGDMBattlePhase : uint8
{
    EsperandoInicio,
    Apertura,          // Primera ráfaga antes del primer turno del jugador.
    TurnoJugador,
    RafagaEnemiga,     // El enemigo pega 5-9 golpes; el jugador hace parry/esquiva.
    Contraataque,      // «Donde cortar» tras una cadena alta de parrys perfectos.
    ResolviendoAccion, // Animación de una acción del jugador en curso.
    Victoria,
    Derrota            // «EL COLOR SE APAGA»
};

/** Calificación de cada golpe de la ráfaga enemiga. */
UENUM(BlueprintType)
enum class EGDMParryGrade : uint8
{
    Perfecto,
    Bueno,
    Esquiva,
    Fallo,
    ContraataquePrimigenio
};

/** Tipo de golpe dentro de una ráfaga. */
UENUM(BlueprintType)
enum class EGDMHitKind : uint8
{
    Normal,
    Pesado,     // Último golpe de la ráfaga: cue distinto, parry perfecto vale doble.
    Finta,      // Amaga: el impacto llega más tarde de lo que sugiere la animación.
    Primigenio  // «Luz negativa»: NO se para con parry normal; exige Contraataque Primigenio.
};

/**
 * Un golpe concreto de una ráfaga enemiga.
 * ImpactTime es el instante exacto (segundos desde el inicio de la ráfaga)
 * contra el que se juzga el parry. Debe coincidir con el Anim Notify de
 * impacto de la animación que lo representa.
 */
USTRUCT(BlueprintType)
struct FGDMFlurryHit
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combate")
    float ImpactTime = 0.8f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combate")
    float Damage = 12.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combate")
    EGDMHitKind Kind = EGDMHitKind::Normal;

    /** Índice del enemigo que golpea (0 = primer Reflejo, 1 = segundo en 1 vs 2). */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combate")
    int32 AttackerIndex = 0;

    /** Se rellena en runtime cuando el golpe queda resuelto. */
    UPROPERTY(BlueprintReadOnly, Category = "Combate")
    bool bResolved = false;
};

/**
 * Patrón de técnica enemiga: nombre, ritmo y golpes.
 * RhythmLabel es el patrón que se muestra al jugador antes de la ráfaga
 * (p. ej. "●●○●"), para que pueda leerlo sin que sea trivial.
 */
USTRUCT(BlueprintType)
struct FGDMEnemyTechnique
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combate")
    FName TechniqueName = TEXT("La melodía se corta");

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combate")
    FText RhythmLabel;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combate")
    TArray<FGDMFlurryHit> Hits;

    /** Si la técnica incluye un golpe Primigenio («Luz negativa»). */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combate")
    bool bContainsPrimordial = false;
};

/** Definición de una habilidad del jugador, editable en Blueprint/DataTable. */
USTRUCT(BlueprintType)
struct FGDMAbilityDef
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combate")
    FName AbilityName;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combate")
    FText Description;

    /** Forma requerida. Solo se usa si bRequiresForm es true. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combate")
    EGDMForm RequiredForm = EGDMForm::Dorada;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combate")
    bool bRequiresForm = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combate")
    int32 ActionPointCost = 3;

    /** Puntos Primigenios que cuesta (0 en habilidades normales). */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combate")
    int32 PrimordialPointCost = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combate")
    float Damage = 30.0f;

    /** Fractura que aplica al objetivo (0-100). */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combate")
    float Fracture = 10.0f;

    /** Si golpea a todos los enemigos (p. ej. «El archivo no miente»). */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combate")
    bool bHitsAllEnemies = false;

    /** Cuánto sube el Eclipse al usarla (la forma roja sube más). */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combate")
    float EclipseGain = 4.0f;
};
