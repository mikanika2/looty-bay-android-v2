#include "LootyBayGameMode.h"
#include "Characters/LootyPlayerCharacter.h"

ALootyBayGameMode::ALootyBayGameMode()
{
    DefaultPawnClass = ALootyPlayerCharacter::StaticClass();
}