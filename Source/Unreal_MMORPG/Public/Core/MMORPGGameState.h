#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "MMORPGGameState.generated.h"

UCLASS()
class UNREAL_MMORPG_API AMMORPGGameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	AMMORPGGameState();

	void SetConnectedPlayerCount(int32 NewCount);

	UFUNCTION(BlueprintPure, Category = "MMORPG|World")
	int32 GetConnectedPlayerCount() const { return ConnectedPlayerCount; }

protected:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

private:
	UPROPERTY(ReplicatedUsing = OnRep_ConnectedPlayerCount)
	int32 ConnectedPlayerCount;

	UFUNCTION()
	void OnRep_ConnectedPlayerCount();
};
