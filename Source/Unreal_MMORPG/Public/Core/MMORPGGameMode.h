#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "MMORPGGameMode.generated.h"

class AMMORPGPlayerController;
class AMMORPGPlayerState;

UCLASS()
class UNREAL_MMORPG_API AMMORPGGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AMMORPGGameMode();

protected:
	virtual void PostLogin(APlayerController* NewPlayer) override;
	virtual void Logout(AController* Exiting) override;
	virtual void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;

};
