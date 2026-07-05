#include "Core/MMORPGPlayerState.h"

#include "Net/UnrealNetwork.h"

AMMORPGPlayerState::AMMORPGPlayerState()
{
	CharacterLevel = 1;
	MaxHealth = 100.0f;
	CurrentHealth = MaxHealth;
}

void AMMORPGPlayerState::SetCharacterLevel(int32 NewLevel)
{
	if (HasAuthority())
	{
		CharacterLevel = FMath::Max(1, NewLevel);
	}
}

void AMMORPGPlayerState::SetHealth(float NewHealth, float NewMaxHealth)
{
	if (HasAuthority())
	{
		MaxHealth = FMath::Max(1.0f, NewMaxHealth);
		CurrentHealth = FMath::Clamp(NewHealth, 0.0f, MaxHealth);
	}
}

void AMMORPGPlayerState::OnRep_CharacterLevel()
{
}

void AMMORPGPlayerState::OnRep_CurrentHealth()
{
}

void AMMORPGPlayerState::OnRep_MaxHealth()
{
}

void AMMORPGPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AMMORPGPlayerState, CharacterLevel);
	DOREPLIFETIME(AMMORPGPlayerState, CurrentHealth);
	DOREPLIFETIME(AMMORPGPlayerState, MaxHealth);
}
