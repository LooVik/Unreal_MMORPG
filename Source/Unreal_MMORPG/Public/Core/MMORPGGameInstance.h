#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "Interfaces/OnlineSessionInterface.h"
#include "MMORPGGameInstance.generated.h"

UCLASS()
class UNREAL_MMORPG_API UMMORPGGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	UMMORPGGameInstance();

	UFUNCTION(BlueprintCallable, Category = "MMORPG|Session")
	void HostGame(int32 MaxPlayers = 64);

	UFUNCTION(BlueprintCallable, Category = "MMORPG|Session")
	void JoinGame(const FString& Address);

protected:
	virtual void Init() override;

private:
	void OnCreateSessionComplete(FName SessionName, bool bWasSuccessful);
	void OnJoinSessionComplete(FName SessionName, EOnJoinSessionCompleteResult::Type Result);

	FDelegateHandle CreateSessionDelegateHandle;
	FDelegateHandle JoinSessionDelegateHandle;
};
