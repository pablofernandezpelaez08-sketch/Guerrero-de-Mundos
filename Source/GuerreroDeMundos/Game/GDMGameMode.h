#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GDMGameMode.generated.h"

/**
 * GameMode por defecto. En el Blueprint hijo (o en el nivel) se asignan
 * DefaultPawnClass = BP_Paul y, si se quiere, el BattleManager del mapa.
 */
UCLASS(Blueprintable)
class GUERRERODEMUNDOS_API AGDMGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AGDMGameMode();
};
