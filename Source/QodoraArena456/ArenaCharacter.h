#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "ArenaCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UStaticMeshComponent;
class USkeletalMesh;

// Third-person player. WASD + mouse, Shift sprint, Space jump (legacy input, no Enhanced Input).
// Body is an original teal tracksuit placeholder made from basic shapes. If you imported the
// game-ready GLB characters, the matching skeletal mesh is loaded automatically at runtime;
// you can also assign any skeletal mesh to CharacterMesh in the editor (see README-BN.md).
UCLASS()
class QODORAARENA456_API AArenaCharacter : public ACharacter
{
	GENERATED_BODY()
public:
	AArenaCharacter();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	void SetFrozen(bool bFrozen);   // red light / menu lock
	bool IsFrozen() const { return bFrozen; }
	void PlayFall();                // stylized elimination fall

	UPROPERTY(VisibleAnywhere, Category = "Arena") TObjectPtr<USpringArmComponent> CameraBoom;
	UPROPERTY(VisibleAnywhere, Category = "Arena") TObjectPtr<UCameraComponent> FollowCamera;
	UPROPERTY(VisibleAnywhere, Category = "Arena") TObjectPtr<UStaticMeshComponent> TorsoMesh;
	UPROPERTY(VisibleAnywhere, Category = "Arena") TObjectPtr<UStaticMeshComponent> HeadMesh;
	// Editable in editor: assign imported V2_01_Player_Male_GameReady skeletal mesh here if you prefer.
	UPROPERTY(EditAnywhere, Category = "Arena") TObjectPtr<USkeletalMesh> AssignedMesh;

	int32 PlayerNumber = 456;
private:
	void MoveForward(float Value);
	void MoveRight(float Value);
	void Turn(float Value);
	void LookUp(float Value);
	void SprintPressed();
	void SprintReleased();
	bool bFrozen = false;
	bool bFalling = false;
	float FallAlpha = 0.0f;
	float WalkBob = 0.0f;
};
