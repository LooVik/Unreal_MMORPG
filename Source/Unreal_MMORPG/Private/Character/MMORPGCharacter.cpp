#include "Character/MMORPGCharacter.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "InputActionValue.h"
#include "InputModifiers.h"
#include "UObject/ConstructorHelpers.h"

AMMORPGCharacter::AMMORPGCharacter()
{
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;
	SetReplicateMovement(true);
	AutoPossessPlayer = EAutoReceiveInput::Player0;

	GetCapsuleComponent()->InitCapsuleSize(42.0f, 96.0f);

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	UCharacterMovementComponent* Movement = GetCharacterMovement();
	Movement->bOrientRotationToMovement = true;
	Movement->RotationRate = FRotator(0.0f, 500.0f, 0.0f);
	Movement->JumpZVelocity = 500.0f;
	Movement->AirControl = 0.35f;
	Movement->MaxWalkSpeed = 500.0f;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 350.0f;
	CameraBoom->bUsePawnControlRotation = true;
	CameraBoom->bEnableCameraLag = true;
	CameraBoom->CameraLagSpeed = 12.0f;
	CameraBoom->TargetOffset = FVector(0.0f, 0.0f, 70.0f);
	CameraBoom->SocketOffset = FVector(0.0f, 30.0f, 60.0f);
	CameraBoom->bDoCollisionTest = true;

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	static ConstructorHelpers::FObjectFinder<USkeletalMesh> MannyMesh(
		TEXT("/Game/Characters/Mannequins/Meshes/SKM_Manny_Simple.SKM_Manny_Simple"));
	static ConstructorHelpers::FClassFinder<UAnimInstance> MannyAnim(
		TEXT("/Game/Characters/Mannequins/Anims/Unarmed/ABP_Unarmed"));

	if (MannyMesh.Succeeded())
	{
		GetMesh()->SetSkeletalMesh(MannyMesh.Object);
		GetMesh()->SetRelativeLocationAndRotation(
			FVector(0.0f, 0.0f, -90.0f),
			FRotator(0.0f, -90.0f, 0.0f));
	}
	if (MannyAnim.Succeeded())
	{
		GetMesh()->SetAnimInstanceClass(MannyAnim.Class);
	}

}

void AMMORPGCharacter::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	EnsureMannequinMesh();
}

void AMMORPGCharacter::EnsureMannequinMesh()
{
	USkeletalMeshComponent* MeshComponent = GetMesh();
	if (!MeshComponent)
	{
		return;
	}

	if (MeshComponent->GetSkeletalMeshAsset())
	{
		return;
	}

	static const TCHAR* MeshPaths[] = {
		TEXT("/Game/Characters/Mannequins/Meshes/SKM_Manny_Simple.SKM_Manny_Simple"),
		TEXT("/Game/AstraArena/Characters/Mannequins/Meshes/SKM_Manny_Simple.SKM_Manny_Simple"),
	};

	static const TCHAR* AnimPaths[] = {
		TEXT("/Game/Characters/Mannequins/Anims/Unarmed/ABP_Unarmed.ABP_Unarmed_C"),
		TEXT("/Game/AstraArena/Characters/Mannequins/Anims/Unarmed/ABP_Unarmed.ABP_Unarmed_C"),
	};

	for (const TCHAR* Path : MeshPaths)
	{
		if (USkeletalMesh* LoadedMesh = LoadObject<USkeletalMesh>(nullptr, Path))
		{
			MeshComponent->SetSkeletalMesh(LoadedMesh);
			MeshComponent->SetRelativeLocation(FVector(0.0f, 0.0f, -90.0f));
			MeshComponent->SetRelativeRotation(FRotator(0.0f, -90.0f, 0.0f));
			MeshComponent->SetVisibility(true);
			MeshComponent->SetHiddenInGame(false);
			break;
		}
	}

	// Anim optional — mesh alone is enough to see the mannequin (T-pose if anim missing)
	for (const TCHAR* Path : AnimPaths)
	{
		if (UClass* AnimClass = LoadClass<UAnimInstance>(nullptr, Path))
		{
			MeshComponent->SetAnimInstanceClass(AnimClass);
			break;
		}
	}
}

void AMMORPGCharacter::EnsureInputAssetsExist()
{
	if (MoveForwardAction && MoveRightAction && LookAction && JumpAction && DefaultMappingContext)
	{
		return;
	}

	MoveForwardAction = NewObject<UInputAction>(this, TEXT("IA_AAO_MoveForward"));
	MoveForwardAction->ValueType = EInputActionValueType::Axis1D;

	MoveRightAction = NewObject<UInputAction>(this, TEXT("IA_AAO_MoveRight"));
	MoveRightAction->ValueType = EInputActionValueType::Axis1D;

	LookAction = NewObject<UInputAction>(this, TEXT("IA_AAO_Look"));
	LookAction->ValueType = EInputActionValueType::Axis2D;

	JumpAction = NewObject<UInputAction>(this, TEXT("IA_AAO_Jump"));
	JumpAction->ValueType = EInputActionValueType::Boolean;

	DefaultMappingContext = NewObject<UInputMappingContext>(this, TEXT("IMC_AAO_Default"));
	DefaultMappingContext->MapKey(MoveForwardAction, EKeys::W);
	{
		FEnhancedActionKeyMapping& SMapping = DefaultMappingContext->MapKey(MoveForwardAction, EKeys::S);
		SMapping.Modifiers.Add(NewObject<UInputModifierNegate>(this, TEXT("NegateBackward")));
	}
	DefaultMappingContext->MapKey(MoveRightAction, EKeys::D);
	{
		FEnhancedActionKeyMapping& AMapping = DefaultMappingContext->MapKey(MoveRightAction, EKeys::A);
		AMapping.Modifiers.Add(NewObject<UInputModifierNegate>(this, TEXT("NegateLeft")));
	}
	DefaultMappingContext->MapKey(LookAction, EKeys::Mouse2D);
	DefaultMappingContext->MapKey(JumpAction, EKeys::SpaceBar);
}

void AMMORPGCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	AddMappingContext();
}

void AMMORPGCharacter::BeginPlay()
{
	Super::BeginPlay();
	EnsureMannequinMesh();
	EnsureInputAssetsExist();
	AddMappingContext();
}

void AMMORPGCharacter::AddMappingContext()
{
	if (!DefaultMappingContext)
	{
		return;
	}

	if (APlayerController* PlayerController = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* InputSubsystem =
			ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			InputSubsystem->AddMappingContext(DefaultMappingContext, 0);
		}
	}
}

void AMMORPGCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	EnsureInputAssetsExist();

	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInput->BindAction(MoveForwardAction, ETriggerEvent::Triggered, this, &AMMORPGCharacter::MoveForward);
		EnhancedInput->BindAction(MoveRightAction, ETriggerEvent::Triggered, this, &AMMORPGCharacter::MoveRight);
		EnhancedInput->BindAction(LookAction, ETriggerEvent::Triggered, this, &AMMORPGCharacter::Look);
		EnhancedInput->BindAction(JumpAction, ETriggerEvent::Started, this, &AMMORPGCharacter::JumpStarted);
		EnhancedInput->BindAction(JumpAction, ETriggerEvent::Completed, this, &AMMORPGCharacter::JumpStopped);
	}
}

void AMMORPGCharacter::MoveForward(const FInputActionValue& Value)
{
	if (Controller == nullptr)
	{
		return;
	}

	const FRotator Rotation = Controller->GetControlRotation();
	const FRotator YawRotation(0.0f, Rotation.Yaw, 0.0f);
	const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	AddMovementInput(Direction, Value.Get<float>());
}

void AMMORPGCharacter::MoveRight(const FInputActionValue& Value)
{
	if (Controller == nullptr)
	{
		return;
	}

	const FRotator Rotation = Controller->GetControlRotation();
	const FRotator YawRotation(0.0f, Rotation.Yaw, 0.0f);
	const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
	AddMovementInput(Direction, Value.Get<float>());
}

void AMMORPGCharacter::Look(const FInputActionValue& Value)
{
	const FVector2D LookAxisVector = Value.Get<FVector2D>();
	AddControllerYawInput(LookAxisVector.X);
	AddControllerPitchInput(LookAxisVector.Y);
}

void AMMORPGCharacter::JumpStarted()
{
	Jump();
}

void AMMORPGCharacter::JumpStopped()
{
	StopJumping();
}
