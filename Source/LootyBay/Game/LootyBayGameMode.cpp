#include "LootyBayGameMode.h"
#include "Characters/LootyPlayerCharacter.h"
#include "LootyPlayerController.h"

ALootyBayGameMode::ALootyBayGameMode()
{
    DefaultPawnClass = ALootyPlayerCharacter::StaticClass();
    PlayerControllerClass = ALootyPlayerController::StaticClass();
}