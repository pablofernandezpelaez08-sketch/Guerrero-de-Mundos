#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Combat/GDMCombatTypes.h"
#include "GDMEnemyCharacter.generated.h"

class UGDMCombatantComponent;
class UAnimMontage;

/**
 * El Reflejo: la misma silueta que Paul, en ceniza gris y ojos rojos,
 * con pequeños errores (el hilo en la muñeca equivocada).
 * Reutiliza las animaciones de Paul con ritmos propios por técnica.
 */
UCLASS(Blueprintable)
class GUERRERODEMUNDOS_API AGDMEnemyCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AGDMEnemyCharacter();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combate")
    TObjectPtr<UGDMCombatantComponent> Combat;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combate")
    FText DisplayName;

    /**
     * Patrones de técnica configurables en Blueprint.
     * Si está vacío, el BattleManager usa sus patrones por defecto
     * («La melodía se corta», «Hilo en la muñeca equivocada», «Nunca existió»).
     * Los ImpactTime deben coincidir con los Anim Notify de impacto.
     */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combate|Técnicas")
    TArray<FGDMEnemyTechnique> Techniques;

    // Montajes asignables en Blueprint (assets binarios, ver Content/README.md).
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animación")
    TObjectPtr<UAnimMontage> AttackMontage;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animación")
    TObjectPtr<UAnimMontage> HitReactMontage;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animación")
    TObjectPtr<UAnimMontage> BrokenMontage;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animación")
    TObjectPtr<UAnimMontage> DeathMontage;

    /** Deshilado de «Nunca existió»: material/Niagara en Blueprint. */
    UFUNCTION(BlueprintImplementableEvent, Category = "Presentación")
    void OnExecutedFX();
};
