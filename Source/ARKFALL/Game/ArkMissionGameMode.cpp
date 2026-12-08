#include "Game/ArkMissionGameMode.h"
#include "Game/ArkGameState.h"

void AArkMissionGameMode::StartPlay()
{
	Super::StartPlay();
	if (AArkGameState* GS = GetGameState<AArkGameState>())
	{
		GS->SetSessionPhase(EArkSessionPhase::MissionInProgress);
	}
}
