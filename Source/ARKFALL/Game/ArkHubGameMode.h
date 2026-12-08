#pragma once

#include "CoreMinimal.h"
#include "Game/ArkGameModeBase.h"
#include "ArkHubGameMode.generated.h"

/** Server rules for the Hub map. */
UCLASS()
class ARKFALL_API AArkHubGameMode : public AArkGameModeBase
{
	GENERATED_BODY()

public:
	virtual void StartPlay() override;
};
