#include "ArenaNPC.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"
#include "UObject/UObjectGlobals.h"
#include "UObject/ConstructorHelpers.h"

static UStaticMesh* LoadShape(const TCHAR* Path)
{
	return LoadObject<UStaticMesh>(nullptr, Path);
}
static void Tint(UStaticMeshComponent* Comp, const FLinearColor& Color)
{
	if (!Comp) return;
	UMaterialInterface* Base = LoadObject<UMaterialInterface>(nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial"));
	if (Base)
	{
		UMaterialInstanceDynamic* Dyn = UMaterialInstanceDynamic::Create(Base, Comp);
		if (Dyn) { Dyn->SetVectorParameterValue(TEXT("Color"), Color); Comp->SetMaterial(0, Dyn); }
	}
}

AArenaNPC::AArenaNPC()
{
	PrimaryActorTick.bCanEverTick = true;
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	LegsMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Legs"));
	LegsMesh->SetupAttachment(RootComponent);
	BodyMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Body"));
	BodyMesh->SetupAttachment(RootComponent);
	HeadMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Head"));
	HeadMesh->SetupAttachment(RootComponent);
	for (UStaticMeshComponent* C : { LegsMesh.Get(), BodyMesh.Get(), HeadMesh.Get() })
	{
		C->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		C->SetCastShadow(false);
	}
}

void AArenaNPC::SetupPerson(const FLinearColor& BodyColor, const FLinearColor& HeadColor, float Scale, bool bMask)
{
	LegsMesh->SetStaticMesh(LoadShape(TEXT("/Engine/BasicShapes/Cylinder")));
	LegsMesh->SetRelativeLocation(FVector(0, 0, 45 * Scale));
	LegsMesh->SetRelativeScale3D(FVector(0.42f * Scale, 0.42f * Scale, 0.9f * Scale));
	Tint(LegsMesh.Get(), BodyColor * 0.8f);

	BodyMesh->SetStaticMesh(LoadShape(TEXT("/Engine/BasicShapes/Cylinder")));
	BodyMesh->SetRelativeLocation(FVector(0, 0, 125 * Scale));
	BodyMesh->SetRelativeScale3D(FVector(0.55f * Scale, 0.55f * Scale, 0.85f * Scale));
	Tint(BodyMesh.Get(), BodyColor);

	HeadMesh->SetStaticMesh(LoadShape(TEXT("/Engine/BasicShapes/Sphere")));
	HeadMesh->SetRelativeLocation(FVector(0, 0, 185 * Scale));
	HeadMesh->SetRelativeScale3D(FVector(0.34f * Scale, 0.34f * Scale, 0.38f * Scale));
	Tint(HeadMesh.Get(), bMask ? FLinearColor(0.05f, 0.05f, 0.05f) : HeadColor);
	BaseLocation = GetActorLocation();
}

void AArenaNPC::EliminateStylized()
{
	if (!bAlive) return;
	bAlive = false;
	bFalling = true;
	bHasMoveTarget = false;
}

void AArenaNPC::ResetPerson(const FVector& NewLocation, float NewYaw)
{
	bAlive = true;
	bFalling = false;
	FallAlpha = 0.0f;
	bHasMoveTarget = false;
	SetActorLocation(NewLocation);
	SetActorRotation(FRotator(0, NewYaw, 0));
	BaseLocation = NewLocation;
	SetActorHiddenInGame(false);
}

void AArenaNPC::SetHeadYaw(float YawDegrees)
{
	if (HeadMesh) HeadMesh->SetRelativeRotation(FRotator(0, YawDegrees, 0));
}

void AArenaNPC::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (bFalling && FallAlpha < 1.0f)
	{
		FallAlpha = FMath::Min(1.0f, FallAlpha + DeltaSeconds * 2.2f);
		FRotator R = GetActorRotation();
		R.Pitch = -88.0f * FallAlpha;
		SetActorRotation(R);
		FVector L = GetActorLocation();
		L.Z = BaseLocation.Z + 10.0f * FallAlpha;
		SetActorLocation(L);
		return;
	}
	if (!bAlive) return;
	if (bHasMoveTarget)
	{
		FVector Loc = GetActorLocation();
		FVector To = MoveTarget - Loc; To.Z = 0;
		float Dist = To.Size();
		if (Dist < 40.0f) { bHasMoveTarget = false; }
		else
		{
			BobPhase += DeltaSeconds * 9.0f;
			FVector Step = To.GetSafeNormal() * MoveSpeed * DeltaSeconds;
			Loc += Step;
			Loc.Z = BaseLocation.Z + FMath::Abs(FMath::Sin(BobPhase)) * 7.0f;
			SetActorLocation(Loc);
			SetActorRotation(FRotator(0, To.Rotation().Yaw, 0));
		}
	}
}
