#include "ArenaHUD.h"
#include "ArenaGameMode.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Engine/Font.h"
#include "Engine/World.h"

void AArenaHUD::Text(const FString& S, float X, float Y, const FLinearColor& Color, float Scale)
{
	UFont* Font = GEngine ? GEngine->GetMediumFont() : nullptr;
	DrawText(S, Color, X, Y, Font, Scale, false);
}

void AArenaHUD::Bar(float X, float Y, float W, float H, float Alpha, const FLinearColor& Color, const FString& Label)
{
	DrawRect(FLinearColor(0, 0, 0, 0.55f), X - 2, Y - 2, W + 4, H + 4);
	DrawRect(Color, X, Y, W * FMath::Clamp(Alpha, 0.0f, 1.0f), H);
	if (!Label.IsEmpty()) Text(Label, X, Y + H + 4, FLinearColor::White, 0.9f);
}

void AArenaHUD::DrawHUD()
{
	Super::DrawHUD();
	if (!Canvas) return;
	AArenaGameMode* GM = GetWorld() ? Cast<AArenaGameMode>(GetWorld()->GetAuthGameMode()) : nullptr;
	if (!GM) return;
	const float W = Canvas->SizeX;
	const float H = Canvas->SizeY;

	// Top bar: title, alive, prize, timer, graphics
	DrawRect(FLinearColor(0.02f, 0.02f, 0.05f, 0.72f), 0, 0, W, 64);
	Text(TEXT("QODORA ARENA 456"), 18, 10, FLinearColor(1.0f, 0.35f, 0.65f), 1.35f);
	Text(FString::Printf(TEXT("Alive: %d / 456"), GM->AliveCount), 18, 38, FLinearColor::White, 1.0f);
	FString Prize = FString::Printf(TEXT("Prize pool: %s"), *GM->PrizeText());
	float PW = 0, PH = 0;
	if (GEngine && GEngine->GetMediumFont()) Canvas->TextSize(GEngine->GetMediumFont(), Prize, PW, PH);
	Text(Prize, FMath::Max(320.0f, W * 0.5f - PW * 0.5f), 16, FLinearColor(1.0f, 0.85f, 0.25f), 1.15f);
	if (GM->TimeLeft > 0.0f)
	{
		FLinearColor TC = GM->TimeLeft < 15.0f ? FLinearColor(1, 0.25f, 0.25f) : FLinearColor::White;
		Text(GM->TimerText(), W - 150, 12, TC, 1.5f);
	}
	static const TCHAR* GfxNames[] = { TEXT("LOW 720p"), TEXT("MEDIUM"), TEXT("HIGH"), TEXT("ULTRA") };
	Text(FString::Printf(TEXT("Graphics: %s  [F2]"), GfxNames[FMath::Clamp(GM->GraphicsLevel, 0, 3)]), W - 250, 40, FLinearColor(0.7f, 0.9f, 1.0f), 0.9f);

	// Announcement (voice line text fallback) + objective
	if (!GM->Announcement.IsEmpty())
	{
		DrawRect(FLinearColor(0, 0, 0, 0.55f), W * 0.5f - 430, 76, 860, 44);
		float AW = 0, AH = 0;
		if (GEngine && GEngine->GetMediumFont()) Canvas->TextSize(GEngine->GetMediumFont(), GM->Announcement, AW, AH);
		FLinearColor AC = FLinearColor::White;
		if (GM->CurrentGame == EArenaGame::RedLight)
			AC = GM->bGreenLight ? FLinearColor(0.3f, 1.0f, 0.45f) : FLinearColor(1.0f, 0.3f, 0.3f);
		Text(GM->Announcement, W * 0.5f - AW * 0.5f, 86, AC, 1.25f);
	}
	if (!GM->Objective.IsEmpty()) Text(GM->Objective, 18, H - 86, FLinearColor(1, 1, 1, 0.95f), 1.05f);
	if (!GM->SubLine.IsEmpty()) Text(GM->SubLine, 18, H - 58, FLinearColor(0.85f, 0.95f, 1.0f), 1.0f);
	Text(TEXT("WASD move | Mouse look | Shift sprint | Space jump | E action | Q alt | O/X vote | Esc menu"), 18, H - 30, FLinearColor(1, 1, 1, 0.65f), 0.9f);

	// Meters
	if (!GM->MeterALabel.IsEmpty()) Bar(W * 0.5f - 220, H - 150, 440, 18, GM->MeterA, FLinearColor(0.1f, 0.85f, 0.6f), GM->MeterALabel);
	if (!GM->MeterBLabel.IsEmpty()) Bar(W * 0.5f - 220, H - 112, 440, 14, GM->MeterB, FLinearColor(1.0f, 0.35f, 0.3f), GM->MeterBLabel);

	// Menu panel
	if (GM->CurrentGame == EArenaGame::Menu)
	{
		float PX = W * 0.5f - 340, PY = 150;
		DrawRect(FLinearColor(0.03f, 0.03f, 0.08f, 0.85f), PX, PY, 680, 430);
		Text(TEXT("CHOOSE A GAME  (number keys)"), PX + 24, PY + 16, FLinearColor(1.0f, 0.5f, 0.75f), 1.3f);
		const TCHAR* Lines[] = {
			TEXT("ENTER  Red Light, Green Light  (Season 1 + 2, full loop)"),
			TEXT("1  Ddakji (recruitment)        2  Dalgona / Honeycomb"),
			TEXT("3  Tug of War                  4  Marbles (odd/even)"),
			TEXT("5  Glass Bridge (18 pairs)     6  Final Squid Court"),
			TEXT("7  Six-Legged Pentathlon       8  Mingle (10/4/3/6/2)"),
			TEXT("9  Recruiter: Bread/Lottery, RPS Minus One, Roulette"),
			TEXT("0  Vote O / X"),
			TEXT(""),
			TEXT("456 players. Each elimination adds 100,000,000 won."),
			TEXT("Max prize 45,600,000,000 won. Original voice + sound."),
			TEXT("Low mode shows ~59 visible players, simulates all 456.")
		};
		float Y = PY + 58;
		for (const TCHAR* L : Lines) { Text(L, PX + 24, Y, FLinearColor::White, 1.05f); Y += 30; }
	}
	if (GM->CurrentGame == EArenaGame::Vote)
	{
		DrawRect(FLinearColor(0, 0, 0, 0.6f), W * 0.5f - 330, H * 0.5f - 90, 660, 180);
		Text(TEXT("VOTE"), W * 0.5f - 40, H * 0.5f - 75, FLinearColor(1.0f, 0.85f, 0.25f), 1.6f);
		Text(TEXT("O  =  CONTINUE the games"), W * 0.5f - 200, H * 0.5f - 20, FLinearColor(0.4f, 1.0f, 0.5f), 1.25f);
		Text(TEXT("X  =  STOP and share the prize"), W * 0.5f - 200, H * 0.5f + 22, FLinearColor(1.0f, 0.45f, 0.45f), 1.25f);
	}
	if (!GM->bPlayerAlive)
		Text(TEXT("ELIMINATED - press Esc for menu, Enter to retry Red Light"), W * 0.5f - 300, H * 0.5f, FLinearColor(1, 0.3f, 0.3f), 1.3f);
}
