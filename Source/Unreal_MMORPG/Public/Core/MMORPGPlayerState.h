#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "MMORPGPlayerState.generated.h"

UCLASS()
class UNREAL_MMORPG_API AMMORPGPlayerState : public APlayerState
{
	GENERATED_BODY()

public:
	AMMORPGPlayerState();

	UFUNCTION(BlueprintPure, Category = "MMORPG|Character")
	int32 GetCharacterLevel() const { return CharacterLevel; }

	UFUNCTION(BlueprintPure, Category = "MMORPG|Character")
	float GetCurrentHealth() const { return CurrentHealth; }

	UFUNCTION(BlueprintPure, Category = "MMORPG|Character")
	float GetMaxHealth() const { return MaxHealth; }

	void SetCharacterLevel(int32 NewLevel);
	void SetHealth(float NewHealth, float NewMaxHealth);

protected:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

private:
	UPROPERTY(ReplicatedUsing = OnRep_CharacterLevel)
	int32 CharacterLevel;

	UPROPERTY(ReplicatedUsing = OnRep_CurrentHealth)
	float CurrentHealth;

	UPROPERTY(ReplicatedUsing = OnRep_MaxHealth)
	float MaxHealth;

	UFUNCTION()
	void OnRep_CharacterLevel();

	UFUNCTION()
	void OnRep_CurrentHealth();

	UFUNCTION()
	void OnRep_MaxHealth();
};
