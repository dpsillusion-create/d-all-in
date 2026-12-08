#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "ArkGameModeBase.generated.h"

/** Shared server-side rules for Hub and Mission. Exists only on the server. */
UCLASS(Abstract)
class ARKFALL_API AArkGameModeBase : public AGameModeBase
{
	GENERATED_BODY()

public:
	AArkGameModeBase();

	virtual FString InitNewPlayer(APlayerController* NewPlayerController, const FUniqueNetIdRepl& UniqueId,
		const FString& Options, const FString& Portal = TEXT("")) override;
	virtual void PostLogin(APlayerController* NewPlayer) override;
	virtual void Logout(AController* Exiting) override;

protected:
	/** Max length of a profile id accepted from the login URL. */
	static constexpr int32 MaxProfileIdLength = 32;

	static FString SanitizeProfileId(const FString& Raw);
};
