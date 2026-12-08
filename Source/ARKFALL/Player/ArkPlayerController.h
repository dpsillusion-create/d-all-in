#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "InputActionValue.h"
#include "ArkPlayerController.generated.h"

class UInputAction;
class UInputMappingContext;

/**
 * Local input + client-side presentation. Input actions are created at runtime so the
 * prototype does not depend on binary .uasset input files; designers may later replace
 * them with assets via the EditDefaultsOnly overrides.
 */
UCLASS()
class ARKFALL_API AArkPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, Category = "Ark|Input")
	float LookSensitivity = 1.0f;

protected:
	virtual void SetupInputComponent() override;

	void BuildDefaultInput();

	void HandleMove(const FInputActionValue& Value);
	void HandleLook(const FInputActionValue& Value);
	void HandleJumpStarted();
	void HandleJumpCompleted();
	void HandleSprintStarted();
	void HandleSprintCompleted();
	void HandleAimStarted();
	void HandleAimCompleted();
	void HandleFireStarted();

	UPROPERTY(EditDefaultsOnly, Category = "Ark|Input")
	TObjectPtr<UInputMappingContext> DefaultMappingContext;

	UPROPERTY(Transient) TObjectPtr<UInputAction> MoveAction;
	UPROPERTY(Transient) TObjectPtr<UInputAction> LookAction;
	UPROPERTY(Transient) TObjectPtr<UInputAction> JumpAction;
	UPROPERTY(Transient) TObjectPtr<UInputAction> SprintAction;
	UPROPERTY(Transient) TObjectPtr<UInputAction> AimAction;
	UPROPERTY(Transient) TObjectPtr<UInputAction> FireAction;
};
