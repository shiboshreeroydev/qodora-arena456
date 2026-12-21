#include "ArenaGameMode.h"
#include "ArenaCharacter.h"
#include "ArenaHUD.h"
#include "ArenaNPC.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/LightComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/SkyLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/DirectionalLight.h"
#include "Engine/PointLight.h"
#include "Engine/SkyLight.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "InputCoreTypes.h"
#include "Materials/MaterialInterface.h"
#include "Sound/SoundBase.h"
#include "UObject/UObjectGlobals.h"

AArenaGameMode::AArenaGameMode()
{
	DefaultPawnClass = AArenaCharacter::StaticClass();
	HUDClass = AArenaHUD::StaticClass();
	PrimaryActorTick.bCanEverTick = true;
}

APlayerController* AArenaGameMode::PC()
{
	return UGameplayStatics::GetPlayerController(GetWorld(), 0);
}
AArenaCharacter* AArenaGameMode::PlayerChar()
{
	return Cast<AArenaCharacter>(UGameplayStatics::GetPlayerPawn(GetWorld(), 0));
}
bool AArenaGameMode::KeyPressed(const FKey& Key)
{
	APlayerController* C = PC();
	if (!C) return false;
	bool Down = C->IsInputKeyDown(Key);
	bool Was = PrevKey.Contains(Key) ? PrevKey[Key] : false;
	PrevKey.Add(Key, Down);
	return Down && !Was;
}

FString AArenaGameMode::PrizeText() const
{
	// 45,600,000,000 style with commas
	FString S = FString::Printf(TEXT("%lld"), (long long)PrizePoolWon);
	FString Out;
	int32 Count = 0;
	for (int32 i = S.Len() - 1; i >= 0; --i)
	{
		Out = FString::Chr(S[i]) + Out;
		if (++Count % 3 == 0 && i > 0) Out = TEXT(",") + Out;
	}
	return Out + TEXT(" won");
}
FString AArenaGameMode::TimerText() const
{
	int32 T = FMath::Max(0, FMath::CeilToInt(TimeLeft));
	return FString::Printf(TEXT("%d:%02d"), T / 60, T % 60);
}

void AArenaGameMode::PlaySfx(const FString& AssetName, float Volume)
{
	if (AssetName.IsEmpty()) return;
	USoundBase* Sound = nullptr;
	if (TObjectPtr<USoundBase>* Found = SoundCache.Find(AssetName)) Sound = Found->Get();
	else
	{
		// Imported layout: /Game/Audio/Voice/VO_*, /Game/Audio/SFX/SFX_*, /Game/Audio/Music/MUS_*
		FString Folder = AssetName.StartsWith(TEXT("VO_")) ? TEXT("Voice") :
			(AssetName.StartsWith(TEXT("MUS_")) ? TEXT("Music") : TEXT("SFX"));
		FString Path = FString::Printf(TEXT("/Game/Audio/%s/%s"), *Folder, *AssetName);
		Sound = LoadObject<USoundBase>(nullptr, *Path);
		SoundCache.Add(AssetName, Sound); // cache null too: HUD text is the fallback
	}
	if (Sound) UGameplayStatics::PlaySound2D(GetWorld(), Sound, Volume);
}
void AArenaGameMode::Announce(const FString& Text, const FString& VoiceAsset)
{
	Announcement = Text;
	PlaySfx(VoiceAsset, 1.0f);
	UE_LOG(LogTemp, Log, TEXT("QodoraArena456: %s"), *Text);
}

AActor* AArenaGameMode::SpawnBox(const FVector& Loc, const FVector& Scale, const FLinearColor& Color, const FString& Name)
{
	AActor* A = GetWorld()->SpawnActor<AActor>(AActor::StaticClass(), Loc, FRotator::ZeroRotator);
	if (!A) return nullptr;
#if WITH_EDITOR
	A->SetActorLabel(Name); // editor-only API: must not compile into game builds
#endif
	UStaticMeshComponent* Mesh = NewObject<UStaticMeshComponent>(A, TEXT("Mesh"));
	Mesh->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube")));
	Mesh->SetWorldScale3D(Scale);
	Mesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	Mesh->SetCollisionProfileName(TEXT("BlockAll"));
	UMaterialInterface* Base = LoadObject<UMaterialInterface>(nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial"));
	if (Base)
	{
		UMaterialInstanceDynamic* Dyn = UMaterialInstanceDynamic::Create(Base, Mesh);
		if (Dyn) { Dyn->SetVectorParameterValue(TEXT("Color"), Color); Mesh->SetMaterial(0, Dyn); }
	}
	A->SetRootComponent(Mesh);
	Mesh->RegisterComponent();
	A->SetActorLocation(Loc);
	Mesh->SetWorldLocation(Loc);
	Mesh->SetWorldScale3D(Scale);
	return A;
}

void AArenaGameMode::BuildArena()
{
	UWorld* World = GetWorld();
	// Lights (movable, no baked lighting needed on Low)
	ADirectionalLight* Sun = World->SpawnActor<ADirectionalLight>(FVector(0, 0, 3000), FRotator(-55, -35, 0));
	if (Sun && Sun->GetLightComponent())
	{
		Sun->GetLightComponent()->SetMobility(EComponentMobility::Movable);
		Sun->GetLightComponent()->SetIntensity(2.6f);
		Sun->GetLightComponent()->SetCastShadows(false); // Low-PC friendly
	}
	ASkyLight* Sky = World->SpawnActor<ASkyLight>(FVector(0, 0, 2000), FRotator::ZeroRotator);
	if (Sky && Sky->GetLightComponent())
	{
		Sky->GetLightComponent()->SetMobility(EComponentMobility::Movable);
		Sky->GetLightComponent()->SetIntensity(0.9f);
	}
	APointLight* Fill = World->SpawnActor<APointLight>(FVector(0, 0, 1400), FRotator::ZeroRotator);
	if (Fill && Fill->GetLightComponent())
	{
		Fill->GetLightComponent()->SetMobility(EComponentMobility::Movable);
		Fill->GetLightComponent()->SetIntensity(120000.0f);
		Fill->GetLightComponent()->SetAttenuationRadius(9000.0f);
		Fill->GetLightComponent()->SetCastShadows(false);
	}

	const FLinearColor Sand(0.76f, 0.66f, 0.45f);
	const FLinearColor WallPink(0.85f, 0.55f, 0.62f);
	const FLinearColor WallTeal(0.15f, 0.55f, 0.55f);
	// Ground + painted court lines (original layout)
	SpawnBox(FVector(0, 0, -50), FVector(90, 60, 1), Sand, TEXT("ArenaFloor"));
	SpawnBox(FVector(FinishX, 0, 6), FVector(0.35f, 44, 0.12f), FLinearColor(1, 0.2f, 0.2f), TEXT("FinishLine"));
	SpawnBox(FVector(-2600, 0, 6), FVector(0.35f, 44, 0.12f), FLinearColor::White, TEXT("StartLine"));
	// Squid court outline near centre (for Final game)
	SpawnBox(FVector(0, -900, 6), FVector(16, 0.25f, 0.12f), FLinearColor::White, TEXT("CourtLineA"));
	SpawnBox(FVector(0, 900, 6), FVector(16, 0.25f, 0.12f), FLinearColor::White, TEXT("CourtLineB"));
	SpawnBox(FVector(-800, 0, 6), FVector(0.25f, 18, 0.12f), FLinearColor::White, TEXT("CourtLineC"));
	SpawnBox(FVector(800, 0, 6), FVector(0.25f, 18, 0.12f), FLinearColor::White, TEXT("CourtLineD"));
	// Walls
	SpawnBox(FVector(0, -3000, 500), FVector(90, 1, 10), WallPink, TEXT("WallSouth"));
	SpawnBox(FVector(0, 3000, 500), FVector(90, 1, 10), WallPink, TEXT("WallNorth"));
	SpawnBox(FVector(-4500, 0, 500), FVector(1, 60, 10), WallTeal, TEXT("WallWest"));
	SpawnBox(FVector(4500, 0, 500), FVector(1, 60, 10), WallTeal, TEXT("WallEast"));
	// Colourful stair blocks (original pastel geometry, dormitory vibe)
	const FLinearColor Pastels[] = {
		FLinearColor(0.95f, 0.6f, 0.7f), FLinearColor(0.5f, 0.85f, 0.8f),
		FLinearColor(0.98f, 0.85f, 0.45f), FLinearColor(0.65f, 0.7f, 0.95f) };
	for (int32 i = 0; i < 8; ++i)
	{
		SpawnBox(FVector(-3800 + i * 260, -2550, 120 + i * 90), FVector(2.4f, 3.2f, 1.2f + i * 0.7f), Pastels[i % 4], FString::Printf(TEXT("StairBlock%d"), i));
		SpawnBox(FVector(3800 - i * 260, 2550, 120 + i * 90), FVector(2.4f, 3.2f, 1.2f + i * 0.7f), Pastels[(i + 2) % 4], FString::Printf(TEXT("StairBlockB%d"), i));
	}
	// Doll tower at the finish end + giant doll (original design, rotating head)
	SpawnBox(FVector(2900, 0, 350), FVector(2.2f, 2.2f, 7), FLinearColor(0.45f, 0.3f, 0.2f), TEXT("DollTower"));
	Doll = World->SpawnActor<AArenaNPC>(FVector(2900, 0, 720), FRotator(0, 180, 0));
	if (Doll)
	{
		Doll->SetupPerson(FLinearColor(0.95f, 0.55f, 0.15f), FLinearColor(0.92f, 0.75f, 0.6f), 2.6f);
#if WITH_EDITOR
		Doll->SetActorLabel(TEXT("GiantDoll"));
#endif
	}
	// Glass bridge props (two rows of panels, visual)
	for (int32 i = 0; i < 18; ++i)
	{
		float X = -2200 + i * 260.0f;
		SpawnBox(FVector(X, 2100, 320), FVector(2.2f, 2.2f, 0.18f), FLinearColor(0.65f, 0.9f, 1.0f, 0.9f), FString::Printf(TEXT("GlassL%d"), i));
		SpawnBox(FVector(X, 2450, 320), FVector(2.2f, 2.2f, 0.18f), FLinearColor(0.65f, 0.9f, 1.0f, 0.9f), FString::Printf(TEXT("GlassR%d"), i));
	}
	// Mingle rooms (coloured door blocks)
	for (int32 i = 0; i < 6; ++i)
	{
		SpawnBox(FVector(-2500 + i * 1000, -2150, 260), FVector(5, 1.2f, 5.2f), Pastels[i % 4], FString::Printf(TEXT("MingleRoom%d"), i));
	}
	SpawnPeople();
}

void AArenaGameMode::SpawnPeople()
{
	UWorld* World = GetWorld();
	const FLinearColor Teal(0.0f, 0.48f, 0.45f);
	const FLinearColor Skin(0.85f, 0.62f, 0.45f);
	// ~59 visible players in Low mode (456 simulated in numbers)
	for (int32 i = 0; i < 59; ++i)
	{
		int32 Col = i % 10;
		int32 Row = i / 10;
		FVector Loc(-2750 + Row * 130.0f, -1350 + Col * 300.0f, 0);
		AArenaNPC* N = World->SpawnActor<AArenaNPC>(Loc, FRotator(0, 0, 0));
		if (!N) continue;
		N->SetupPerson(Teal, Skin, 1.0f);
		N->PlayerNumber = i + 1;
		N->MoveSpeed = FMath::RandRange(190.0f, 300.0f);
		Npcs.Add(N);
	}
	// Pink guards along the walls (original masked design)
	const FLinearColor Pink(0.92f, 0.25f, 0.45f);
	for (int32 i = 0; i < 10; ++i)
	{
		float X = -3000 + i * 650.0f;
		for (float Y : { -1750.0f, 1750.0f })
		{
			AArenaNPC* G = World->SpawnActor<AArenaNPC>(FVector(X, Y, 0), FRotator(0, Y < 0 ? 90 : -90, 0));
			if (!G) continue;
			G->SetupPerson(Pink, Skin, 1.05f, true);
			G->bIsGuard = true;
			Guards.Add(G);
		}
	}
	Defender = World->SpawnActor<AArenaNPC>(FVector(500, 0, 0), FRotator(0, 180, 0));
	if (Defender)
	{
		Defender->SetupPerson(FLinearColor(0.75f, 0.15f, 0.2f), Skin, 1.05f);
		Defender->SetActorHiddenInGame(true);
	}
}

void AArenaGameMode::ResetPeopleToStart()
{
	for (int32 i = 0; i < Npcs.Num(); ++i)
	{
		int32 Col = i % 10;
		int32 Row = i / 10;
		Npcs[i]->ResetPerson(FVector(-2750 + Row * 130.0f, -1350 + Col * 300.0f, 0), 0);
	}
	if (AArenaCharacter* P = PlayerChar())
	{
		P->SetActorLocation(PlayerStart);
		P->SetActorRotation(FRotator(0, 0, 0));
		P->SetFrozen(false);
	}
	if (APlayerController* C = PC()) C->SetControlRotation(FRotator(-12, 0, 0));
}

void AArenaGameMode::EliminateSimulated(int32 Count, bool bVisibleFall)
{
	Count = FMath::Min(Count, FMath::Max(0, AliveCount - 1));
	if (Count <= 0) return;
	AliveCount -= Count;
	PrizePoolWon = FMath::Min<int64>(45600000000LL, PrizePoolWon + (int64)Count * 100000000LL);
	if (bVisibleFall)
	{
		int32 Fallen = 0;
		for (const TObjectPtr<AArenaNPC>& N : Npcs)
		{
			if (Fallen >= FMath::Min(Count, 6)) break;
			if (N->bAlive && FMath::RandBool()) { N->EliminateStylized(); Fallen++; }
		}
	}
	PlaySfx(TEXT("SFX_EliminationPop"), 0.8f);
	PlaySfx(TEXT("SFX_PrizeDing"), 0.6f);
}

void AArenaGameMode::EliminatePlayer(const FString& Reason)
{
	if (!bPlayerAlive) return;
	bPlayerAlive = false;
	AliveCount = FMath::Max(1, AliveCount - 1);
	PrizePoolWon = FMath::Min<int64>(45600000000LL, PrizePoolWon + 100000000LL);
	if (AArenaCharacter* P = PlayerChar()) P->PlayFall();
	Announce(Reason, TEXT("VO_YouEliminated"));
	PlaySfx(TEXT("SFX_Buzzer"), 0.9f);
	Objective = TEXT("Eliminated. Press Esc for menu, or Enter to retry Red Light Green Light.");
	CurrentGame = EArenaGame::Ended;
}

void AArenaGameMode::PassGame(const FString& Reason)
{
	Announce(Reason, TEXT("VO_Win"));
	PlaySfx(TEXT("SFX_Chime"), 0.9f);
	BeginVote();
}

void AArenaGameMode::BeginVote()
{
	CurrentGame = EArenaGame::Vote;
	TimeLeft = 0;
	MeterALabel = TEXT(""); MeterBLabel = TEXT("");
	Objective = TEXT("Vote: O = continue games, X = stop and share prize.");
	SubLine = FString::Printf(TEXT("If you stop now, each of %d players shares about %s."),
		AliveCount, *FString::Printf(TEXT("%lld won"), (long long)(AliveCount > 0 ? PrizePoolWon / AliveCount : 0)));
	Announce(TEXT("It is time to vote."), TEXT("VO_Vote"));
	PlaySfx(TEXT("SFX_DoorLock"), 0.5f);
}

void AArenaGameMode::BeginPlay()
{
	Super::BeginPlay();
	BuildArena();
	ResetPeopleToStart();
	Announce(TEXT("Welcome, players. Choose a game."), TEXT("VO_Welcome"));
	PlaySfx(TEXT("MUS_MenuLoop"), 0.55f);
	PlaySfx(TEXT("VO_FrontMan_Intro"), 0.9f);
	if (APlayerController* C = PC())
	{
		C->bShowMouseCursor = false;
		// NOTE: FInputModeGameOnly lives in UMG; not used, so no UMG module dependency.
	}
}

void AArenaGameMode::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	// Global keys
	if (KeyPressed(EKeys::Escape))
	{
		CurrentGame = EArenaGame::Menu;
		TimeLeft = 0; MeterALabel = TEXT(""); MeterBLabel = TEXT("");
		bPlayerAlive = true;
		ResetPeopleToStart();
		Announce(TEXT("Choose a game."), TEXT(""));
		Objective = TEXT("Press 1-9 / 0 to choose a game. Enter = Red Light Green Light.");
		SubLine = TEXT("");
	}
	if (KeyPressed(EKeys::F2))
	{
		GraphicsLevel = (GraphicsLevel + 1) % 4;
		if (APlayerController* C = PC())
		{
			// Low default for Intel UHD; Ultra is for strong GPU / PS5-class hardware.
			const TCHAR* Cmds[4] = {
				TEXT("r.ScreenPercentage 75 | sg.ShadowQuality 0 | sg.TextureQuality 1 | sg.EffectsQuality 0 | sg.PostProcessQuality 0"),
				TEXT("r.ScreenPercentage 85 | sg.ShadowQuality 1 | sg.TextureQuality 2 | sg.EffectsQuality 1 | sg.PostProcessQuality 1"),
				TEXT("r.ScreenPercentage 100 | sg.ShadowQuality 2 | sg.TextureQuality 3 | sg.EffectsQuality 2 | sg.PostProcessQuality 2"),
				TEXT("r.ScreenPercentage 100 | sg.ShadowQuality 3 | sg.TextureQuality 3 | sg.EffectsQuality 3 | sg.PostProcessQuality 3")
			};
			C->ConsoleCommand(Cmds[GraphicsLevel]);
		}
		SubLine = FString::Printf(TEXT("Graphics level changed. Press F2 again to cycle Low/Medium/High/Ultra."));
		PlaySfx(TEXT("SFX_Chime"), 0.5f);
	}
	if (CurrentGame == EArenaGame::Menu || CurrentGame == EArenaGame::Ended)
	{
		if (KeyPressed(EKeys::Enter)) StartGame(EArenaGame::RedLight);
		else if (KeyPressed(EKeys::One)) StartGame(EArenaGame::Ddakji);
		else if (KeyPressed(EKeys::Two)) StartGame(EArenaGame::Dalgona);
		else if (KeyPressed(EKeys::Three)) StartGame(EArenaGame::TugOfWar);
		else if (KeyPressed(EKeys::Four)) StartGame(EArenaGame::Marbles);
		else if (KeyPressed(EKeys::Five)) StartGame(EArenaGame::GlassBridge);
		else if (KeyPressed(EKeys::Six)) StartGame(EArenaGame::FinalSquid);
		else if (KeyPressed(EKeys::Seven)) StartGame(EArenaGame::Pentathlon);
		else if (KeyPressed(EKeys::Eight)) StartGame(EArenaGame::Mingle);
		else if (KeyPressed(EKeys::Nine)) StartGame(EArenaGame::Recruiter);
		else if (KeyPressed(EKeys::Zero)) BeginVote();
		return;
	}
	if (CurrentGame == EArenaGame::Vote)
	{
		if (KeyPressed(EKeys::O))
		{
			PlaySfx(TEXT("SFX_Chime"), 0.8f);
			Announce(TEXT("Majority chose O. The games continue."), TEXT("VO_FrontMan_Vote"));
			StartGame(EArenaGame::RedLight);
		}
		else if (KeyPressed(EKeys::X))
		{
			CurrentGame = EArenaGame::Ended;
			Announce(TEXT("Majority chose X. Games stopped. Prize shared."), TEXT("VO_FrontMan_Winner"));
			Objective = FString::Printf(TEXT("You go home with about %lld won. Press Esc for menu."),
				(long long)(AliveCount > 0 ? PrizePoolWon / AliveCount : 0));
			SubLine = TEXT("");
		}
		return;
	}
	// Timer for active games
	if (TimeLeft > 0.0f)
	{
		TimeLeft -= DeltaSeconds;
		if (TimeLeft <= 10.0f && !bWarned10s)
		{
			bWarned10s = true;
			PlaySfx(TEXT("VO_TimeWarning"), 0.9f);
			PlaySfx(TEXT("SFX_Heartbeat"), 0.8f);
		}
		if (TimeLeft <= 0.0f)
		{
			TimeLeft = 0;
			EliminatePlayer(TEXT("Time is over. Player eliminated."));
			return;
		}
	}
	if (CurrentGame == EArenaGame::RedLight) TickRedLight(DeltaSeconds);
	else TickMiniGames(DeltaSeconds);
}
