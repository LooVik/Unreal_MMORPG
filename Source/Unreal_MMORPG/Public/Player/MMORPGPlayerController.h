#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "MMORPGPlayerController.generated.h"

UCLASS()
class UNREAL_MMORPG_API AMMORPGPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AMMORPGPlayerController();

protected:
	virtual void BeginPlay() override;
	virtual void OnPossess(APawn* InPawn) override;

private:
	void ConfigureInputModeForGameplay();
};
