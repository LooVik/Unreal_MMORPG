#include "Core/MMORPGGameState.h"

#include "Net/UnrealNetwork.h"

AMMORPGGameState::AMMORPGGameState()
{
	ConnectedPlayerCount = 0;
}

void AMMORPGGameState::SetConnectedPlayerCount(int32 NewCount)
{
	if (HasAuthority())
	{
		ConnectedPlayerCount = NewCount;
	}
}

void AMMORPGGameState::OnRep_ConnectedPlayerCount()
{
}

void AMMORPGGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AMMORPGGameState, ConnectedPlayerCount);
}
