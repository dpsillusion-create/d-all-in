#include "Player/ArkPlayerController.h"
#include "ArkLog.h"
#include "Player/ArkCharacter.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "InputModifiers.h"

namespace
{
	UInputAction* MakeAction(UObject* Outer, const TCHAR* Name, EInputActionValueType Type)
	{
		UInputAction* Action = NewObject<UInputAction>(Outer, Name);
		Action->ValueType = Type;
		return Action;
	}
}

void AArkPlayerController::BuildDefaultInput()
{
	MoveAction   = MakeAction(this, TEXT("IA_Move"),   EInputActionValueType::Axis2D);
	LookAction   = MakeAction(this, TEXT("IA_Look"),   EInputActionValueType::Axis2D);
	JumpAction   = MakeAction(this, TEXT("IA_Jump"),   EInputActionValueType::Boolean);
	SprintAction = MakeAction(this, TEXT("IA_Sprint"), EInputActionValueType::Boolean);
	AimAction    = MakeAction(this, TEXT("IA_Aim"),    EInputActionValueType::Boolean);
	FireAction   = MakeAction(this, TEXT("IA_Fire"),   EInputActionValueType::Boolean);

	if (DefaultMappingContext)
	{
		return; // designer-provided asset wins (must reference the same actions)
	}

	UInputMappingContext* IMC = NewObject<UInputMappingContext>(this, TEXT("IMC_ArkDefault"));

	// WASD -> 2D axis (X = right, Y = forward)
	{
		FEnhancedActionKeyMapping& W = IMC->MapKey(MoveAction, EKeys::W);
		W.Modifiers.Add(NewObject<UInputModifierSwizzleAxis>(IMC)); // YXZ: put value on Y
		FEnhancedActionKeyMapping& S = IMC->MapKey(MoveAction, EKeys::S);
		S.Modifiers.Add(NewObject<UInputModifierSwizzleAxis>(IMC));
		S.Modifiers.Add(NewObject<UInputModifierNegate>(IMC));
		FEnhancedActionKeyMapping& A = IMC->MapKey(MoveAction, EKeys::A);
		A.Modifiers.Add(NewObject<UInputModifierNegate>(IMC));
		IMC->MapKey(MoveAction, EKeys::D);
		IMC->MapKey(MoveAction, EKeys::Gamepad_Left2D);
	}

	IMC->MapKey(LookAction, EKeys::Mouse2D);
	IMC->MapKey(JumpAction, EKeys::SpaceBar);
	IMC->MapKey(SprintAction, EKeys::LeftShift);
	IMC->MapKey(AimAction, EKeys::RightMouseButton);
	IMC->MapKey(FireAction, EKeys::LeftMouseButton);

	DefaultMappingContext = IMC;
}

void AArkPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	BuildDefaultInput();

	if (ULocalPlayer* LP = GetLocalPlayer())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = LP->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
		{
			Subsystem->ClearAllMappings();
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
		}
	}

	UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(InputComponent);
	if (!EIC)
	{
		UE_LOG(LogArk, Error, TEXT("InputComponent is not an EnhancedInputComponent - check DefaultInput.ini"));
		return;
	}

	EIC->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ThisClass::HandleMove);
	EIC->BindAction(LookAction, ETriggerEvent::Triggered, this, &ThisClass::HandleLook);
	EIC->BindAction(JumpAction, ETriggerEvent::Started, this, &ThisClass::HandleJumpStarted);
	EIC->BindAction(JumpAction, ETriggerEvent::Completed, this, &ThisClass::HandleJumpCompleted);
	EIC->BindAction(SprintAction, ETriggerEvent::Started, this, &ThisClass::HandleSprintStarted);
	EIC->BindAction(SprintAction, ETriggerEvent::Completed, this, &ThisClass::HandleSprintCompleted);
	EIC->BindAction(AimAction, ETriggerEvent::Started, this, &ThisClass::HandleAimStarted);
	EIC->BindAction(AimAction, ETriggerEvent::Completed, this, &ThisClass::HandleAimCompleted);
	EIC->BindAction(FireAction, ETriggerEvent::Started, this, &ThisClass::HandleFireStarted);
}

void AArkPlayerController::HandleMove(const FInputActionValue& Value)
{
	APawn* P = GetPawn();
	if (!P)
	{
		return;
	}
	const FVector2D Axis = Value.Get<FVector2D>();
	const FRotator YawRot(0.f, GetControlRotation().Yaw, 0.f);
	P->AddMovementInput(FRotationMatrix(YawRot).GetUnitAxis(EAxis::X), Axis.Y);
	P->AddMovementInput(FRotationMatrix(YawRot).GetUnitAxis(EAxis::Y), Axis.X);
}

void AArkPlayerController::HandleLook(const FInputActionValue& Value)
{
	const FVector2D Axis = Value.Get<FVector2D>() * LookSensitivity;
	AddYawInput(Axis.X);
	AddPitchInput(Axis.Y); // requires bEnableLegacyInputScales=False (DefaultInput.ini)
}

void AArkPlayerController::HandleJumpStarted()
{
	if (ACharacter* C = GetCharacter()) { C->Jump(); }
}

void AArkPlayerController::HandleJumpCompleted()
{
	if (ACharacter* C = GetCharacter()) { C->StopJumping(); }
}

void AArkPlayerController::HandleSprintStarted()
{
	if (AArkCharacter* C = GetPawn<AArkCharacter>()) { C->SetSprintInput(true); }
}

void AArkPlayerController::HandleSprintCompleted()
{
	if (AArkCharacter* C = GetPawn<AArkCharacter>()) { C->SetSprintInput(false); }
}

void AArkPlayerController::HandleAimStarted()
{
	if (AArkCharacter* C = GetPawn<AArkCharacter>()) { C->SetAimInput(true); }
}

void AArkPlayerController::HandleAimCompleted()
{
	if (AArkCharacter* C = GetPawn<AArkCharacter>()) { C->SetAimInput(false); }
}

void AArkPlayerController::HandleFireStarted()
{
	// Day 4: forwarded to the weapon component (client prediction + ServerFire).
	UE_LOG(LogArk, Verbose, TEXT("Fire pressed (weapon system pending, Day 4)"));
}
