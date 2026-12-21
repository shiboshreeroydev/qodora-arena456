#include "ArenaCharacter.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/InputComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/SkeletalMesh.h"
#include "Engine/StaticMesh.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"
#include "Math/RotationMatrix.h"
#include "UObject/UObjectGlobals.h"

static void TintComp(UStaticMeshComponent* Comp, const FLinearColor& Color)
{
	UMaterialInterface* Base = LoadObject<UMaterialInterface>(nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial"));
	if (Base && Comp)
	{
		UMaterialInstanceDynamic* Dyn = UMaterialInstanceDynamic::Create(Base, Comp);
		if (Dyn) { Dyn->SetVectorParameterValue(TEXT("Color"), Color); Comp->SetMaterial(0, Dyn); }
	}
}

AArenaCharacter::AArenaCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	GetCapsuleComponent()->InitCapsuleSize(38.0f, 92.0f);
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = true;
	bUseControllerRotationRoll = false;

	UCharacterMovementComponent* Move = GetCharacterMovement();
	Move->bOrientRotationToMovement = false;
	Move->RotationRate = FRotator(0, 540, 0);
	Move->JumpZVelocity = 520.0f;
	Move->AirControl = 0.35f;
	Move->MaxWalkSpeed = 420.0f;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 420.0f;
	CameraBoom->bUsePawnControlRotation = true;
	CameraBoom->SocketOffset = FVector(0, 0, 70);

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom.Get(), USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;
	FollowCamera->FieldOfView = 80.0f;

	// Original teal tracksuit placeholder (player 456).
	TorsoMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Torso"));
	TorsoMesh->SetupAttachment(RootComponent);
	TorsoMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	TorsoMesh->SetCastShadow(false);
	HeadMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Head"));
	HeadMesh->SetupAttachment(RootComponent);
	HeadMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	HeadMesh->SetCastShadow(false);

	// Built-in skeletal mesh component: keep it, hide until a real mesh is assigned/loaded.
	if (GetMesh())
	{
		GetMesh()->SetRelativeLocation(FVector(0, 0, -92));
		GetMesh()->SetRelativeRotation(FRotator(0, -90, 0));
		GetMesh()->SetCastShadow(false);
	}
}

void AArenaCharacter::BeginPlay()
{
	Super::BeginPlay();
	TorsoMesh->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cylinder")));
	TorsoMesh->SetRelativeLocation(FVector(0, 0, 5));
	TorsoMesh->SetRelativeScale3D(FVector(0.58f, 0.58f, 1.55f));
	TintComp(TorsoMesh.Get(), FLinearColor(0.0f, 0.45f, 0.42f)); // teal tracksuit
	HeadMesh->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Sphere")));
	HeadMesh->SetRelativeLocation(FVector(0, 0, 92));
	HeadMesh->SetRelativeScale3D(FVector(0.36f, 0.36f, 0.40f));
	TintComp(HeadMesh.Get(), FLinearColor(0.85f, 0.62f, 0.45f));

	// Try to use the imported game-ready character automatically (harmless if not imported yet).
	USkeletalMesh* Found = AssignedMesh.Get();
	if (!Found)
	{
		const TCHAR* Candidates[] = {
			TEXT("/Game/Characters/V2_01_Player_Male_GameReady"),
			TEXT("/Game/Characters/V2_01_Player_Male_GameReady/V2_01_Player_Male_GameReady"),
			TEXT("/Game/Characters/Player_Male"),
			TEXT("/Game/Characters/SK_Player")
		};
		for (const TCHAR* Path : Candidates)
		{
			Found = LoadObject<USkeletalMesh>(nullptr, Path);
			if (Found) break;
		}
	}
	if (Found && GetMesh())
	{
		GetMesh()->SetSkeletalMeshAsset(Found); // SetSkeletalMesh is deprecated since UE 5.1
		GetMesh()->SetVisibility(true);
		TorsoMesh->SetVisibility(false);
		HeadMesh->SetVisibility(false);
		UE_LOG(LogTemp, Log, TEXT("QodoraArena456: player skeletal mesh loaded: %s"), *Found->GetName());
	}
	else
	{
		if (GetMesh()) GetMesh()->SetVisibility(false);
		UE_LOG(LogTemp, Log, TEXT("QodoraArena456: using teal placeholder body (import characters to replace)."));
	}
}

void AArenaCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &AArenaCharacter::MoveForward);
	PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &AArenaCharacter::MoveRight);
	PlayerInputComponent->BindAxis(TEXT("Turn"), this, &AArenaCharacter::Turn);
	PlayerInputComponent->BindAxis(TEXT("LookUp"), this, &AArenaCharacter::LookUp);
	PlayerInputComponent->BindAction(TEXT("Jump"), IE_Pressed, this, &ACharacter::Jump);
	PlayerInputComponent->BindAction(TEXT("Jump"), IE_Released, this, &ACharacter::StopJumping);
	PlayerInputComponent->BindAction(TEXT("Sprint"), IE_Pressed, this, &AArenaCharacter::SprintPressed);
	PlayerInputComponent->BindAction(TEXT("Sprint"), IE_Released, this, &AArenaCharacter::SprintReleased);
}

void AArenaCharacter::MoveForward(float Value)
{
	if (bFrozen || Value == 0.0f) return;
	const FRotator Yaw(0, GetControlRotation().Yaw, 0);
	AddMovementInput(FRotationMatrix(Yaw).GetUnitAxis(EAxis::X), Value);
}
void AArenaCharacter::MoveRight(float Value)
{
	if (bFrozen || Value == 0.0f) return;
	const FRotator Yaw(0, GetControlRotation().Yaw, 0);
	AddMovementInput(FRotationMatrix(Yaw).GetUnitAxis(EAxis::Y), Value);
}
void AArenaCharacter::Turn(float Value) { AddControllerYawInput(Value); }
void AArenaCharacter::LookUp(float Value) { AddControllerPitchInput(Value); }
void AArenaCharacter::SprintPressed() { if (!bFrozen) GetCharacterMovement()->MaxWalkSpeed = 680.0f; }
void AArenaCharacter::SprintReleased() { GetCharacterMovement()->MaxWalkSpeed = 420.0f; }

void AArenaCharacter::SetFrozen(bool bInFrozen)
{
	bFrozen = bInFrozen;
	if (bFrozen) GetCharacterMovement()->StopMovementImmediately();
}
void AArenaCharacter::PlayFall() { bFalling = true; SetFrozen(true); }

void AArenaCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (bFalling && FallAlpha < 1.0f)
	{
		FallAlpha = FMath::Min(1.0f, FallAlpha + DeltaSeconds * 2.0f);
		FRotator R = GetActorRotation(); R.Pitch = -85.0f * FallAlpha; SetActorRotation(R);
		return;
	}
	// Small walk bob so movement reads clearly even with the placeholder body.
	float Speed = GetVelocity().Size2D();
	if (Speed > 30.0f && TorsoMesh->IsVisible())
	{
		WalkBob += DeltaSeconds * (Speed > 500.0f ? 13.0f : 9.0f);
		TorsoMesh->SetRelativeLocation(FVector(0, 0, 5 + FMath::Abs(FMath::Sin(WalkBob)) * 6.0f));
		HeadMesh->SetRelativeLocation(FVector(0, 0, 92 + FMath::Abs(FMath::Sin(WalkBob)) * 6.0f));
	}
}
