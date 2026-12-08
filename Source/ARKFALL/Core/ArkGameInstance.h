#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "ArkGameInstance.generated.h"

/**
 * Client+server game instance. On the client it holds the local profile name
 * and connects to a dedicated server. Persistence lives on the server (Day 9).
 */
UCLASS()
class ARKFALL_API UArkGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	/** Connect to a dedicated server, e.g. Address = "127.0.0.1:7777". Client only. */
	UFUNCTION(BlueprintCallable, Category = "Ark|Network")
	void JoinServer(const FString& Address, const FString& InProfileName);

	UFUNCTION(BlueprintPure, Category = "Ark|Network")
	const FString& GetProfileName() const { return ProfileName; }

protected:
	UPROPERTY(Transient)
	FString ProfileName;
};
