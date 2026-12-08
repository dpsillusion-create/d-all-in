#include "Game/ArkGameModeBase.h"
#include "ArkLog.h"
#include "Game/ArkGameState.h"
#include "Game/ArkPlayerState.h"
#include "Player/ArkCharacter.h"
#include "Player/ArkPlayerController.h"
#include "Engine/World.h"
#include "GameFramework/GameStateBase.h"
#include "Kismet/GameplayStatics.h"

AArkGameModeBase::AArkGameModeBase()
{
	DefaultPawnClass = AArkCharacter::StaticClass();
	PlayerControllerClass = AArkPlayerController::StaticClass();
	PlayerStateClass = AArkPlayerState::StaticClass();
	GameStateClass = AArkGameState::StaticClass();

	// Hub <-> Mission travel keeps connections and PlayerStates (CopyProperties).
	bUseSeamlessTravel = true;
}

FString AArkGameModeBase::SanitizeProfileId(const FString& Raw)
{
	FString Out;
	for (const TCHAR C : Raw)
	{
		if (FChar::IsAlnum(C) || C == TEXT('_') || C == TEXT('-'))
		{
			Out.AppendChar(C);
		}
		if (Out.Len() >= MaxProfileIdLength)
		{
			break;
		}
	}
	return Out;
}

FString AArkGameModeBase::InitNewPlayer(APlayerController* NewPlayerController, const FUniqueNetIdRepl& UniqueId,
	const FString& Options, const FString& Portal)
{
	const FString Result = Super::InitNewPlayer(NewPlayerController, UniqueId, Options, Portal);

	if (AArkPlayerState* PS = NewPlayerController ? NewPlayerController->GetPlayerState<AArkPlayerState>() : nullptr)
	{
		FString Profile = SanitizeProfileId(UGameplayStatics::ParseOption(Options, TEXT("Profile")));
		if (Profile.IsEmpty())
		{
			Profile = FString::Printf(TEXT("Guest%d"), PS->GetPlayerId());
		}
		PS->SetProfileId(Profile);
	}
	return Result;
}

void AArkGameModeBase::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);

	const AArkPlayerState* PS = NewPlayer ? NewPlayer->GetPlayerState<AArkPlayerState>() : nullptr;
	UE_LOG(LogArkNet, Log, TEXT("[%s] PostLogin: Profile=%s Players=%d Map=%s"),
		ARK_NETMODE_STR(GetWorld()),
		PS ? *PS->GetProfileId() : TEXT("?"),
		GameState ? GameState->PlayerArray.Num() : -1,
		*GetWorld()->GetMapName());
}

void AArkGameModeBase::Logout(AController* Exiting)
{
	const AArkPlayerState* PS = Exiting ? Exiting->GetPlayerState<AArkPlayerState>() : nullptr;
	UE_LOG(LogArkNet, Log, TEXT("[%s] Logout: Profile=%s"), ARK_NETMODE_STR(GetWorld()), PS ? *PS->GetProfileId() : TEXT("?"));
	Super::Logout(Exiting);
}
