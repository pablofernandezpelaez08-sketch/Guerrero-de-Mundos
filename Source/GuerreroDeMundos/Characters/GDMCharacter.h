#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GDMCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UGDMCombatantComponent;
class AGDMBattleManager;
class UInputAction;
class UInputMappingContext;
class UAnimMontage;
struct FInputActionValue;

/**
 * Paul: tercera persona para exploración y duelo.
 * Cápsula + spring arm + cámara, movimiento caminar/correr,
 * componente de combate y defensa delegada en el BattleManager.
 *
 * Enhanced Input: crea los Input Actions y el Mapping Context en
 * Content/Input y asígnalos en el Blueprint hijo (ver docs/INSTALACION.md).
 * Sin acciones asignadas, el personaje simplemente no recibe input.
 */
UCLASS(Blueprintable)
class GUERRERODEMUNDOS_API AGDMCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AGDMCharacter();

    virtual void BeginPlay() override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Cámara")
    TObjectPtr<USpringArmComponent> CameraBoom;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Cámara")
    TObjectPtr<UCameraComponent> FollowCamera;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combate")
    TObjectPtr<UGDMCombatantComponent> Combat;

    /** BattleManager del nivel. Si no se asigna, se busca al empezar. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combate")
    TObjectPtr<AGDMBattleManager> BattleManager;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movimiento")
    float WalkSpeed = 320.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movimiento")
    float RunSpeed = 620.0f;

    // --- Enhanced Input (asignar en Blueprint) ---

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
    TObjectPtr<UInputMappingContext> DefaultMappingContext;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
    TObjectPtr<UInputAction> MoveAction;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
    TObjectPtr<UInputAction> LookAction;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
    TObjectPtr<UInputAction> RunAction;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
    TObjectPtr<UInputAction> ParryAction;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
    TObjectPtr<UInputAction> DodgeAction;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
    TObjectPtr<UInputAction> PrimordialCounterAction;

    // Montajes asignables en Blueprint (assets binarios, ver Content/README.md).
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animación")
    TObjectPtr<UAnimMontage> ParryMontage;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animación")
    TObjectPtr<UAnimMontage> DodgeMontage;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animación")
    TObjectPtr<UAnimMontage> AttackMontage;

    /** Defensa: delega en el BattleManager, que juzga la ventana. */
    UFUNCTION(BlueprintCallable, Category = "Combate|Defensa")
    void Parry();

    UFUNCTION(BlueprintCallable, Category = "Combate|Defensa")
    void Dodge();

    UFUNCTION(BlueprintCallable, Category = "Combate|Defensa")
    void PrimordialCounter();

    /** Reproduce un montaje si está asignado (lo llama Blueprint al responder a eventos). */
    UFUNCTION(BlueprintCallable, Category = "Animación")
    void PlayMontageIfSet(UAnimMontage* Montage, float PlayRate = 1.0f);

protected:
    void Move(const FInputActionValue& Value);
    void Look(const FInputActionValue& Value);
    void StartRunning();
    void StopRunning();
};
