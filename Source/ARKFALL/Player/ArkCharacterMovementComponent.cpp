#include "Player/ArkCharacterMovementComponent.h"
#include "GameFramework/Character.h"

// ---------------------------------------------------------------------------
// Saved move: carries Sprint/Aim in the custom compressed flags.
// ---------------------------------------------------------------------------
class FArkSavedMove : public FSavedMove_Character
{
public:
	typedef FSavedMove_Character Super;

	uint8 bSavedWantsToSprint : 1;
	uint8 bSavedWantsToAim : 1;

	FArkSavedMove() : bSavedWantsToSprint(0), bSavedWantsToAim(0) {}

	virtual void Clear() override
	{
		Super::Clear();
		bSavedWantsToSprint = 0;
		bSavedWantsToAim = 0;
	}

	virtual uint8 GetCompressedFlags() const override
	{
		uint8 Result = Super::GetCompressedFlags();
		if (bSavedWantsToSprint) { Result |= FLAG_Custom_0; }
		if (bSavedWantsToAim)    { Result |= FLAG_Custom_1; }
		return Result;
	}

	virtual bool CanCombineWith(const FSavedMovePtr& NewMove, ACharacter* InCharacter, float MaxDelta) const override
	{
		const FArkSavedMove* Other = static_cast<const FArkSavedMove*>(NewMove.Get());
		if (bSavedWantsToSprint != Other->bSavedWantsToSprint || bSavedWantsToAim != Other->bSavedWantsToAim)
		{
			return false;
		}
		return Super::CanCombineWith(NewMove, InCharacter, MaxDelta);
	}

	virtual void SetMoveFor(ACharacter* C, float InDeltaTime, FVector const& NewAccel, FNetworkPredictionData_Client_Character& ClientData) override
	{
		Super::SetMoveFor(C, InDeltaTime, NewAccel, ClientData);
		if (const UArkCharacterMovementComponent* Move = Cast<UArkCharacterMovementComponent>(C->GetCharacterMovement()))
		{
			bSavedWantsToSprint = Move->bWantsToSprint;
			bSavedWantsToAim = Move->bWantsToAim;
		}
	}

	virtual void PrepMoveFor(ACharacter* C) override
	{
		Super::PrepMoveFor(C);
		if (UArkCharacterMovementComponent* Move = Cast<UArkCharacterMovementComponent>(C->GetCharacterMovement()))
		{
			Move->bWantsToSprint = bSavedWantsToSprint;
			Move->bWantsToAim = bSavedWantsToAim;
		}
	}
};

class FArkNetworkPredictionData_Client : public FNetworkPredictionData_Client_Character
{
public:
	explicit FArkNetworkPredictionData_Client(const UCharacterMovementComponent& ClientMovement)
		: FNetworkPredictionData_Client_Character(ClientMovement)
	{
	}

	virtual FSavedMovePtr AllocateNewMove() override
	{
		return FSavedMovePtr(new FArkSavedMove());
	}
};

// ---------------------------------------------------------------------------

UArkCharacterMovementComponent::UArkCharacterMovementComponent()
	: bWantsToSprint(0)
	, bWantsToAim(0)
{
	MaxWalkSpeed = RunSpeed;
	MaxAcceleration = 2400.f;              // fast, responsive start
	BrakingDecelerationWalking = 2000.f;   // short, controlled stop
	GroundFriction = 8.f;
	BrakingFrictionFactor = 1.f;
	JumpZVelocity = 620.f;
	AirControl = 0.35f;
	GravityScale = 1.5f;
	RotationRate = FRotator(0.f, 720.f, 0.f);
	bOrientRotationToMovement = true;
	NavAgentProps.bCanCrouch = true;
	SetIsReplicatedByDefault(true);
}

bool UArkCharacterMovementComponent::IsSprinting() const
{
	if (!bWantsToSprint || bWantsToAim || !IsMovingOnGround() || !CharacterOwner)
	{
		return false;
	}
	const FVector Vel2D = Velocity.GetSafeNormal2D();
	if (Vel2D.IsNearlyZero())
	{
		return false;
	}
	return FVector::DotProduct(Vel2D, CharacterOwner->GetActorForwardVector()) >= SprintMinForwardDot;
}

float UArkCharacterMovementComponent::GetMaxSpeed() const
{
	if (MovementMode == MOVE_Walking || MovementMode == MOVE_NavWalking)
	{
		if (IsCrouching())  { return MaxWalkSpeedCrouched; }
		if (bWantsToAim)    { return AimSpeed; }
		if (IsSprinting())  { return SprintSpeed; }
		return RunSpeed;
	}
	return Super::GetMaxSpeed();
}

void UArkCharacterMovementComponent::UpdateFromCompressedFlags(uint8 Flags)
{
	Super::UpdateFromCompressedFlags(Flags);
	bWantsToSprint = (Flags & FSavedMove_Character::FLAG_Custom_0) != 0;
	bWantsToAim = (Flags & FSavedMove_Character::FLAG_Custom_1) != 0;
}

FNetworkPredictionData_Client* UArkCharacterMovementComponent::GetPredictionData_Client() const
{
	check(PawnOwner != nullptr);
	if (ClientPredictionData == nullptr)
	{
		UArkCharacterMovementComponent* MutableThis = const_cast<UArkCharacterMovementComponent*>(this);
		MutableThis->ClientPredictionData = new FArkNetworkPredictionData_Client(*this);
	}
	return ClientPredictionData;
}
