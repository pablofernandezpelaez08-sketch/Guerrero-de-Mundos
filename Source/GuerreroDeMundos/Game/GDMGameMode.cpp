#include "Game/GDMGameMode.h"
#include "Characters/GDMCharacter.h"

AGDMGameMode::AGDMGameMode()
{
    // Paul en C++ por defecto; el Blueprint hijo puede sustituirlo por BP_Paul.
    DefaultPawnClass = AGDMCharacter::StaticClass();
}
