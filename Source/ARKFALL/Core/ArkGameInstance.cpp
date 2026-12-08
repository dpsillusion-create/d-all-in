#include "Core/ArkGameInstance.h"
#include "ArkLog.h"
#include "GameFramework/PlayerController.h"

void UArkGameInstance::JoinServer(const FString& Address, const FString& InProfileName)
{
	ProfileName = InProfileName.IsEmpty() ? FString(TEXT("Player")) : InProfileName;

	APlayerController* PC = GetFirstLocalPlayerController();
	if (!PC)
	{
		UE_LOG(LogArkNet, Error, TEXT("JoinServer: no local player controller"));
		return;
	}

	// Profile is evaluated server-side in AArkGameModeBase::InitNewPlayer.
	const FString URL = FString::Printf(TEXT("%s?Profile=%s"), *Address, *ProfileName);
	UE_LOG(LogArkNet, Log, TEXT("JoinServer -> %s"), *URL);
	PC->ClientTravel(URL, TRAVEL_Absolute);
}
