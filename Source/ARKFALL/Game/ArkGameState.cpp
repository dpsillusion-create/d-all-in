#include "Game/ArkGameState.h"
#include "ArkLog.h"
#include "Engine/World.h"
#include "Net/UnrealNetwork.h"

void AArkGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AArkGameState, SessionPhase);
}

void AArkGameState::SetSessionPhase(EArkSessionPhase NewPhase)
{
	check(HasAuthority());
	SessionPhase = NewPhase;
	OnRep_SessionPhase();
}

void AArkGameState::OnRep_SessionPhase()
{
	UE_LOG(LogArk, Log, TEXT("[%s] SessionPhase -> %d"), ARK_NETMODE_STR(GetWorld()), static_cast<int32>(SessionPhase));
}
