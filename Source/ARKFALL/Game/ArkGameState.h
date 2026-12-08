#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "ArkGameState.generated.h"

UENUM(BlueprintType)
enum class EArkSessionPhase : uint8
{
	Hub,
	MissionInProgress,
	MissionComplete,
	MissionFailed
};

/** Replicated shared state (session phase; mission objectives follow on Day 9). */
UCLASS()
class ARKFALL_API AArkGameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	/** Server only. */
	void SetSessionPhase(EArkSessionPhase NewPhase);

	UFUNCTION(BlueprintPure, Category = "Ark|Session")
	EArkSessionPhase GetSessionPhase() const { return SessionPhase; }

protected:
	UPROPERTY(ReplicatedUsing = OnRep_SessionPhase, VisibleInstanceOnly, Category = "Ark|Session")
	EArkSessionPhase SessionPhase = EArkSessionPhase::Hub;

	UFUNCTION()
	void OnRep_SessionPhase();
};
