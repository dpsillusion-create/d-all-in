#include "Game/ArkPlayerState.h"
#include "Net/UnrealNetwork.h"

AArkPlayerState::AArkPlayerState()
{
	SetNetUpdateFrequency(10.f);
}

void AArkPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AArkPlayerState, ProfileId);
}

void AArkPlayerState::CopyProperties(APlayerState* PlayerState)
{
	Super::CopyProperties(PlayerState);

	// Keeps the profile across seamless travel Hub <-> Mission.
	if (AArkPlayerState* Other = Cast<AArkPlayerState>(PlayerState))
	{
		Other->ProfileId = ProfileId;
	}
}

void AArkPlayerState::SetProfileId(const FString& InProfileId)
{
	check(HasAuthority());
	ProfileId = InProfileId;
	SetPlayerName(InProfileId);
	ForceNetUpdate();
}
