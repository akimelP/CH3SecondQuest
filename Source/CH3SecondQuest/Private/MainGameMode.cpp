#include "MainGameMode.h"
#include "PlayerPawn.h"
#include "PlayerPawnController.h"

AMainGameMode::AMainGameMode()
{
	DefaultPawnClass = APlayerPawn::StaticClass();
	PlayerControllerClass = APlayerPawnController::StaticClass();
}
