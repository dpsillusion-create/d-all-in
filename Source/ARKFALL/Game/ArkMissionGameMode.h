#pragma once

#include "CoreMinimal.h"
#include "Game/ArkGameModeBase.h"
#include "ArkMissionGameMode.generated.h"

/** Server rules for the Mission map. */
UCLASS()
class ARKFALL_API AArkMissionGameMode : public AArkGameModeBase
{
	GENERATED_BODY()

public:
	virtual void StartPlay() override;
};
