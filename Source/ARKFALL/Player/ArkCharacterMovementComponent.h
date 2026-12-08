#pragma once

#include "CoreMinimal.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "ArkCharacterMovementComponent.generated.h"

/**
 * Movement with predicted sprint and aim states.
 * Sprint/Aim travel inside the saved-move compressed flags, so the client predicts the speed
 * change and the server reconciles it without extra RPCs or correction jitter.
 */
UCLASS()
class ARKFALL_API UArkCharacterMovementComponent : public UCharacterMovementComponent
{
	GENERATED_BODY()

	friend class FArkSavedMove;

public:
	UArkCharacterMovementComponent();

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Ark|Movement")
	float RunSpeed = 480.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Ark|Movement")
	float SprintSpeed = 760.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Ark|Movement")
	float AimSpeed = 260.f;

	/** Sprint only while moving roughly forward (dot of velocity and facing). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Ark|Movement")
	float SprintMinForwardDot = 0.6f;

	void SetWantsToSprint(bool bWants) { bWantsToSprint = bWants; }
	void SetWantsToAim(bool bWants) { bWantsToAim = bWants; }

	UFUNCTION(BlueprintPure, Category = "Ark|Movement")
	bool IsSprinting() const;

	UFUNCTION(BlueprintPure, Category = "Ark|Movement")
	bool WantsToAim() const { return bWantsToAim; }

	virtual float GetMaxSpeed() const override;
	virtual void UpdateFromCompressedFlags(uint8 Flags) override;
	virtual FNetworkPredictionData_Client* GetPredictionData_Client() const override;

protected:
	uint8 bWantsToSprint : 1;
	uint8 bWantsToAim : 1;
};
