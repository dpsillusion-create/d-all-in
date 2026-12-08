#include "Player/ArkCharacter.h"
#include "Player/ArkCharacterMovementComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "GameFramework/SpringArmComponent.h"
#include "Net/UnrealNetwork.h"
#include "UObject/ConstructorHelpers.h"

AArkCharacter::AArkCharacter(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer.SetDefaultSubobjectClass<UArkCharacterMovementComponent>(ACharacter::CharacterMovementComponentName))
{
	PrimaryActorTick.bCanEverTick = true;

	GetCapsuleComponent()->InitCapsuleSize(38.f, 92.f);

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 300.f;
	CameraBoom->SocketOffset = HipSocketOffset;
	CameraBoom->bUsePawnControlRotation = true;
	CameraBoom->bEnableCameraLag = false; // precise aiming: no lag on rotation/position

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;
	FollowCamera->SetFieldOfView(HipFov);

	PlaceholderBody = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PlaceholderBody"));
	PlaceholderBody->SetupAttachment(RootComponent);
	PlaceholderBody->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	PlaceholderBody->SetRelativeScale3D(FVector(0.7f, 0.7f, 1.8f));
	PlaceholderBody->SetRelativeLocation(FVector(0.f, 0.f, -90.f));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderMesh(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	if (CylinderMesh.Succeeded())
	{
		PlaceholderBody->SetStaticMesh(CylinderMesh.Object);
	}

	SetNetUpdateFrequency(60.f);
}

void AArkCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME_CONDITION(AArkCharacter, bIsAiming, COND_SkipOwner);
}

UArkCharacterMovementComponent* AArkCharacter::GetArkMovement() const
{
	return CastChecked<UArkCharacterMovementComponent>(GetCharacterMovement());
}

void AArkCharacter::SetSprintInput(bool bPressed)
{
	GetArkMovement()->SetWantsToSprint(bPressed);
}

void AArkCharacter::SetAimInput(bool bPressed)
{
	if (bIsAiming == bPressed)
	{
		return;
	}
	bIsAiming = bPressed;
	GetArkMovement()->SetWantsToAim(bPressed); // predicted speed via saved moves
	ApplyAimState();

	if (!HasAuthority())
	{
		ServerSetAiming(bPressed);
	}
}

void AArkCharacter::ServerSetAiming_Implementation(bool bNewAiming)
{
	bIsAiming = bNewAiming;
	ApplyAimState();
}

void AArkCharacter::OnRep_IsAiming()
{
	ApplyAimState();
}

void AArkCharacter::ApplyAimState()
{
	// While aiming the body faces the control rotation (strafe); otherwise it faces movement.
	bUseControllerRotationYaw = bIsAiming;
	GetCharacterMovement()->bOrientRotationToMovement = !bIsAiming;
}

void AArkCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	// Camera blending is purely local and never replicated.
	if (IsLocallyControlled())
	{
		const float TargetFov = bIsAiming ? AimFov : HipFov;
		FollowCamera->SetFieldOfView(FMath::FInterpTo(FollowCamera->FieldOfView, TargetFov, DeltaSeconds, CameraBlendSpeed));
		// Day 3: blend to first-person sight socket instead of the TP FOV zoom.
	}
}
