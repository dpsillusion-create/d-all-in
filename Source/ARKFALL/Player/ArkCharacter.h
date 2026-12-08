#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "ArkCharacter.generated.h"

class UCameraComponent;
class USpringArmComponent;
class UStaticMeshComponent;
class UArkCharacterMovementComponent;

/**
 * Player character. Third person by default; ADS switches to first person (Day 3).
 * Day 1/2 state: movement, sprint, aim flag, TP camera, placeholder body mesh.
 */
UCLASS()
class ARKFALL_API AArkCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AArkCharacter(const FObjectInitializer& ObjectInitializer);

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void Tick(float DeltaSeconds) override;

	/** Called by the owning controller (local). */
	void SetSprintInput(bool bPressed);
	void SetAimInput(bool bPressed);

	UFUNCTION(BlueprintPure, Category = "Ark|Character")
	bool IsAiming() const { return bIsAiming; }

	UFUNCTION(BlueprintPure, Category = "Ark|Character")
	UArkCharacterMovementComponent* GetArkMovement() const;

	UCameraComponent* GetFollowCamera() const { return FollowCamera; }

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Ark|Camera")
	TObjectPtr<USpringArmComponent> CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Ark|Camera")
	TObjectPtr<UCameraComponent> FollowCamera;

	/** Visible placeholder until a skeletal character mesh is assigned in a Blueprint subclass. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Ark|Character")
	TObjectPtr<UStaticMeshComponent> PlaceholderBody;

	UPROPERTY(EditDefaultsOnly, Category = "Ark|Camera")
	float HipFov = 90.f;

	UPROPERTY(EditDefaultsOnly, Category = "Ark|Camera")
	float AimFov = 65.f;

	UPROPERTY(EditDefaultsOnly, Category = "Ark|Camera")
	FVector HipSocketOffset = FVector(0.f, 55.f, 65.f);

	UPROPERTY(EditDefaultsOnly, Category = "Ark|Camera")
	float CameraBlendSpeed = 12.f;

	/** Replicated to other clients for aim pose; owner predicts locally. */
	UPROPERTY(ReplicatedUsing = OnRep_IsAiming, BlueprintReadOnly, Category = "Ark|Character")
	bool bIsAiming = false;

	UFUNCTION(Server, Reliable)
	void ServerSetAiming(bool bNewAiming);

	UFUNCTION()
	void OnRep_IsAiming();

	void ApplyAimState();
};
