#include "PlayerPawn.h"
#include "PlayerPawnController.h"
#include "EnhancedInputComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"

APlayerPawn::APlayerPawn()
{
	PrimaryActorTick.bCanEverTick = true;

	CapsuleComp = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Capsule"));
	RootComponent = CapsuleComp;

	SkeletalMeshComp = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SkeletalMesh"));
	SkeletalMeshComp->SetupAttachment(CapsuleComp);

	SpringArmComp = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArmComp->SetupAttachment(CapsuleComp);

	CameraComp = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	CameraComp->SetupAttachment(SpringArmComp);
}

void APlayerPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInput = Cast <UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (APlayerPawnController* PlayerController = Cast<APlayerPawnController>(GetController()))
		{
			if (PlayerController->MoveAction)
			{
				EnhancedInput->BindAction(PlayerController->MoveAction, ETriggerEvent::Triggered, this, &APlayerPawn::Move);

				EnhancedInput->BindAction(PlayerController->MoveAction, ETriggerEvent::Completed, this, &APlayerPawn::StopMove);
			}



			if (PlayerController->LookAction)
			{
				EnhancedInput->BindAction(PlayerController->LookAction, ETriggerEvent::Triggered, this, &APlayerPawn::Look);
			}
		}
	}
}

void APlayerPawn::Move(const FInputActionValue& value)
{
	MoveInput = value.Get<FVector2D>();
}

void APlayerPawn::StopMove()
{
	MoveInput = FVector2D::ZeroVector;
}

void APlayerPawn::Look(const FInputActionValue& value)
{
	LookInput = value.Get<FVector2D>();

	// 좌우 회전
	FRotator YawRotation(0.0f, LookInput.X, 0.0f);
	AddActorLocalRotation(YawRotation);

	// 상하 회전
	const float PreviousPitch = CurrentPitch;

	CurrentPitch -= LookInput.Y;
	CurrentPitch = FMath::Clamp(CurrentPitch, -80.0f, 80.0f);

	const float PitchDelta = CurrentPitch - PreviousPitch;

	FRotator PitchRotation(PitchDelta, 0.0f, 0.0f);
	SpringArmComp->AddLocalRotation(PitchRotation);
}

void APlayerPawn::BeginPlay()
{
	Super::BeginPlay();

}

void APlayerPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	const FVector LocalMovement(MoveInput.X, MoveInput.Y, 0.0f);

	const FVector NormalizedDirection = LocalMovement.GetSafeNormal();

	const FVector DeltaMovement =
		NormalizedDirection * MoveSpeed * DeltaTime;

	AddActorLocalOffset(DeltaMovement);
}