#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "ArkPlayerState.generated.h"

/** Replicated per-player state. Will own inventory (Day 7) and the AbilitySystemComponent (Day 5). */
UCLASS()
class ARKFALL_API AArkPlayerState : public APlayerState
{
	GENERATED_BODY()

public:
	AArkPlayerState();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void CopyProperties(APlayerState* PlayerState) override;

	/** Server only. Stable key used for persistence (prototype: from ?Profile= login option). */
	void SetProfileId(const FString& InProfileId);

	UFUNCTION(BlueprintPure, Category = "Ark|Player")
	const FString& GetProfileId() const { return ProfileId; }

protected:
	UPROPERTY(Replicated, VisibleInstanceOnly, Category = "Ark|Player")
	FString ProfileId;
};
