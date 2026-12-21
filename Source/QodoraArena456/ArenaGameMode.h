#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "ArenaGameMode.generated.h"

class AArenaNPC;
class USoundBase;

UENUM()
enum class EArenaGame : uint8
{
	Menu, Ddakji, RedLight, Dalgona, TugOfWar, Marbles, GlassBridge, FinalSquid,
	Pentathlon, Mingle, Recruiter, Vote, Ended
};

// Qodora Arena 456 game mode.
// Builds the whole arena procedurally at BeginPlay (floor, walls, finish line, doll tower,
// pink guards, visible NPC players), so no hand-authored level assets are required.
// Simulates 456 players / prize pool; shows ~59 visible NPCs in Low mode for integrated GPUs.
// All voice/sound is original: TTS announcer + procedural SFX under /Game/Audio (imported by
// Tools/import_and_setup.py). If audio is not imported yet, HUD text still shows every line.
UCLASS()
class QODORAARENA456_API AArenaGameMode : public AGameModeBase
{
	GENERATED_BODY()
public:
	AArenaGameMode();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	// --- state read by HUD ---
	EArenaGame CurrentGame = EArenaGame::Menu;
	FString Announcement = TEXT("Welcome, players.");
	FString Objective = TEXT("Press 1-9 / 0 to choose a game. Enter = Red Light Green Light.");
	FString SubLine = TEXT("");
	float TimeLeft = 0.0f;
	int32 AliveCount = 456;
	int64 PrizePoolWon = 0;              // +100,000,000 per elimination, max 45,600,000,000
	bool bGreenLight = false;
	float MeterA = 0.0f;                 // generic HUD bar 0..1 (carve / pull / crack ...)
	float MeterB = 0.0f;
	FString MeterALabel = TEXT("");
	FString MeterBLabel = TEXT("");
	bool bPlayerAlive = true;
	int32 GraphicsLevel = 0;             // 0 Low, 1 Medium, 2 High, 3 Ultra (F2 cycles)

	void StartGame(EArenaGame Game);
	void Announce(const FString& Text, const FString& VoiceAsset = TEXT(""));
	void PlaySfx(const FString& AssetName, float Volume = 1.0f);
	FString PrizeText() const;
	FString TimerText() const;
private:
	void BuildArena();
	AActor* SpawnBox(const FVector& Loc, const FVector& Scale, const FLinearColor& Color, const FString& Name);
	void SpawnPeople();
	void ResetPeopleToStart();
	void EliminateSimulated(int32 Count, bool bVisibleFall);
	void EliminatePlayer(const FString& Reason);
	void PassGame(const FString& Reason);
	void BeginVote();
	void TickRedLight(float Dt);
	void TickMiniGames(float Dt);
	bool KeyPressed(const FKey& Key);
	class APlayerController* PC();
	class AArenaCharacter* PlayerChar();

	UPROPERTY() TArray<TObjectPtr<AArenaNPC>> Npcs;
	UPROPERTY() TArray<TObjectPtr<AArenaNPC>> Guards;
	UPROPERTY() TObjectPtr<AArenaNPC> Doll;
	UPROPERTY() TObjectPtr<AArenaNPC> Defender;
	UPROPERTY() TMap<FString, TObjectPtr<USoundBase>> SoundCache;
	TMap<FKey, bool> PrevKey;
	float PhaseTimer = 0.0f;
	float GraceTimer = 0.0f;
	int32 Stage = 0;          // generic sub-stage
	int32 Score = 0;          // generic score (marbles, jegi, bridge step...)
	int32 TargetScore = 0;
	float ValueA = 0.0f;      // generic values per game
	float ValueB = 0.0f;
	bool bWarned10s = false;
	FVector PlayerStart = FVector(-2600, 0, 120);
	float FinishX = 2400.0f;
};
