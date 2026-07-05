#include "Core/MMORPGGameMode.h"

#include "Core/MMORPGGameState.h"
#include "Core/MMORPGPlayerState.h"
#include "Player/MMORPGPlayerController.h"

AMMORPGGameMode::AMMORPGGameMode()
{
	DefaultPawnClass = nullptr; // ponytail: the map owns one visible, pre-placed player
	PlayerControllerClass = AMMORPGPlayerController::StaticClass();
	PlayerStateClass = AMMORPGPlayerState::StaticClass();
	GameStateClass = AMMORPGGameState::StaticClass();
}

void AMMORPGGameMode::InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage)
{
	Super::InitGame(MapName, Options, ErrorMessage);
	bUseSeamlessTravel = true;
}

void AMMORPGGameMode::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);

	if (AMMORPGGameState* MMORPGGameState = GetGameState<AMMORPGGameState>())
	{
		MMORPGGameState->SetConnectedPlayerCount(GetNumPlayers());
	}
}

void AMMORPGGameMode::Logout(AController* Exiting)
{
	Super::Logout(Exiting);

	if (AMMORPGGameState* MMORPGGameState = GetGameState<AMMORPGGameState>())
	{
		MMORPGGameState->SetConnectedPlayerCount(GetNumPlayers());
	}
}
