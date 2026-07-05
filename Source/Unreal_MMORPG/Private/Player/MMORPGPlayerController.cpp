#include "Player/MMORPGPlayerController.h"

AMMORPGPlayerController::AMMORPGPlayerController()
{
	bReplicates = true;
}

void AMMORPGPlayerController::BeginPlay()
{
	Super::BeginPlay();
	ConfigureInputModeForGameplay();
}

void AMMORPGPlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	ConfigureInputModeForGameplay();

	if (InPawn)
	{
		SetViewTargetWithBlend(InPawn, 0.0f);
	}
}

void AMMORPGPlayerController::ConfigureInputModeForGameplay()
{
	FInputModeGameOnly InputMode;
	SetInputMode(InputMode);
	bShowMouseCursor = false;
}
