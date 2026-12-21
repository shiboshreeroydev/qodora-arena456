#pragma once
#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "ArenaHUD.generated.h"

// Canvas HUD: menu, timer, alive count, prize pool, announcements, meters. No UMG assets needed.
UCLASS()
class QODORAARENA456_API AArenaHUD : public AHUD
{
	GENERATED_BODY()
public:
	virtual void DrawHUD() override;
private:
	void Text(const FString& S, float X, float Y, const FLinearColor& Color, float Scale = 1.0f);
	void Bar(float X, float Y, float W, float H, float Alpha, const FLinearColor& Color, const FString& Label);
};
