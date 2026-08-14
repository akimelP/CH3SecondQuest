#include "PlayerPawnController.h"
#include "EnhancedInputSubsystems.h"

APlayerPawnController::APlayerPawnController()
	: InputMappingContext(nullptr), MoveAction(nullptr), LookAction(nullptr){}

void APlayerPawnController::BeginPlay()
{
	Super::BeginPlay();

	if (ULocalPlayer* LocalPlayer = GetLocalPlayer())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
		{
			if (InputMappingContext)
			{
				Subsystem->AddMappingContext(InputMappingContext, 0);
			}
		}
	}
}
