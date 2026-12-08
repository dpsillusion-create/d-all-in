#include "Game/ArkHubGameMode.h"
#include "Game/ArkGameState.h"

void AArkHubGameMode::StartPlay()
{
	Super::StartPlay();
	if (AArkGameState* GS = GetGameState<AArkGameState>())
	{
		GS->SetSessionPhase(EArkSessionPhase::Hub);
	}
}
