#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ArenaNPC.generated.h"

class UStaticMeshComponent;

// Simple visible arena person built from engine basic shapes (no external asset needed).
// Used for the ~59 visible players in Low mode, pink guards, the doll and the defender.
UCLASS()
class QODORAARENA456_API AArenaNPC : public AActor
{
	GENERATED_BODY()
public:
	AArenaNPC();
	virtual void Tick(float DeltaSeconds) override;

	void SetupPerson(const FLinearColor& BodyColor, const FLinearColor& HeadColor, float Scale = 1.0f, bool bMask = false);
	void EliminateStylized();          // fall over, no gore
	void ResetPerson(const FVector& NewLocation, float NewYaw);
	void SetHeadYaw(float YawDegrees);  // doll head turn

	bool bAlive = true;
	bool bIsGuard = false;
	int32 PlayerNumber = 0;
	FVector MoveTarget = FVector::ZeroVector;
	bool bHasMoveTarget = false;
	float MoveSpeed = 220.0f;
	float BobPhase = 0.0f;

	UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> BodyMesh;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> HeadMesh;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> LegsMesh;
private:
	float FallAlpha = 0.0f;
	bool bFalling = false;
	FVector BaseLocation = FVector::ZeroVector;
};
