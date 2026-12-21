#include "ArenaGameMode.h"
#include "ArenaCharacter.h"
#include "ArenaNPC.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "InputCoreTypes.h"

// All non-RLGL games are playable simplified core loops: objective + timer + win/eliminate
// + prize pool + O/X vote. Full Season 1+2 draft data lives in Content/Data/Games.json.

void AArenaGameMode::StartGame(EArenaGame Game)
{
	CurrentGame = Game;
	bPlayerAlive = true;
	bWarned10s = false;
	Stage = 0; Score = 0; ValueA = 0; ValueB = 0;
	MeterA = 0; MeterB = 0; MeterALabel = TEXT(""); MeterBLabel = TEXT("");
	ResetPeopleToStart();
	if (Defender) Defender->SetActorHiddenInGame(Game != EArenaGame::FinalSquid);
	if (Doll) Doll->SetHeadYaw(180.0f);

	switch (Game)
	{
	case EArenaGame::RedLight:
		TimeLeft = 300.0f; // 5:00, Season 1 + 2
		PhaseTimer = 2.0f; bGreenLight = false; GraceTimer = 0;
		Announce(TEXT("Red Light, Green Light. Get ready."), TEXT("VO_RLGL"));
		Objective = TEXT("Cross the RED finish line in 5:00. Move on GREEN, freeze on RED.");
		SubLine = TEXT("WASD + Shift sprint. Doll head turns toward you on Red Light.");
		break;
	case EArenaGame::Ddakji:
		TimeLeft = 60; TargetScore = 3;
		Announce(TEXT("Ddakji. Flip the tile 3 times."), TEXT("VO_Ddakji"));
		Objective = TEXT("Press E when the power bar is in the green zone (0.55-0.85). Flip 3 tiles.");
		MeterALabel = TEXT("Throw power - press E in the zone");
		break;
	case EArenaGame::Dalgona:
		TimeLeft = 600; // 10:00 in story; HUD timer is real, carve fast to finish sooner
		Announce(TEXT("Dalgona. Carve the umbrella shape carefully."), TEXT("VO_Dalgona"));
		Objective = TEXT("HOLD E to carve. Release when crack risk gets high. Reach 100% carve.");
		MeterALabel = TEXT("Carved"); MeterBLabel = TEXT("Crack risk - release E to let it fall");
		SubLine = TEXT("Shapes in story: circle, triangle, star, umbrella. You drew: UMBRELLA.");
		break;
	case EArenaGame::TugOfWar:
		TimeLeft = 90; ValueA = 0.5f;
		Announce(TEXT("Tug of war. Pull together, in rhythm."), TEXT("VO_Tug"));
		Objective = TEXT("Mash E in rhythm to pull. Fill the rope bar to your side before time ends.");
		MeterALabel = TEXT("Rope position (right = your team winning)");
		PlaySfx(TEXT("SFX_RopeCreak"), 0.8f);
		break;
	case EArenaGame::Marbles:
		TimeLeft = 180; Score = 10; TargetScore = 20; // your marbles, win all 20
		Announce(TEXT("Marbles. Win all ten marbles from your partner."), TEXT("VO_Marbles"));
		Objective = TEXT("Partner hides marbles. Press E = guess ODD, Q = guess EVEN. Win all 20.");
		SubLine = TEXT("You have 10 marbles. Partner has 10 marbles.");
		PlaySfx(TEXT("SFX_MarbleClick"), 0.8f);
		break;
	case EArenaGame::GlassBridge:
		TimeLeft = 960; // 16:00 story timer
		Score = 0; TargetScore = 18;
		Announce(TEXT("Glass stepping stones. 18 pairs. Choose carefully."), TEXT("VO_Glass"));
		Objective = TEXT("Press A = left panel, D = right panel. One is tempered, one breaks.");
		SubLine = TEXT("Step 0 / 18. Hint: tempered glass sounds deeper - listen for the chime.");
		break;
	case EArenaGame::FinalSquid:
		TimeLeft = 180;
		Announce(TEXT("Final game. Reach the head of the squid court."), TEXT("VO_Final"));
		Objective = TEXT("Run to the far RED line (squid head). Defender chases you - do not get caught.");
		SubLine = TEXT("Attacker vs Defender. Sprint with Shift, jump with Space.");
		if (Defender) { Defender->ResetPerson(FVector(500, 0, 0), 180); Defender->SetActorHiddenInGame(false); }
		break;
	case EArenaGame::Pentathlon:
		TimeLeft = 300; Stage = 0; Score = 0;
		Announce(TEXT("Six-legged pentathlon. Five stations, one team."), TEXT("VO_Pentathlon"));
		Objective = TEXT("Station 1/5 Ddakji: press E in the power zone.");
		MeterALabel = TEXT("Station progress");
		break;
	case EArenaGame::Mingle:
		TimeLeft = 45; Stage = 0;
		Announce(TEXT("Mingle. Listen for the number."), TEXT("VO_Mingle"));
		PlaySfx(TEXT("MUS_MingleLoop"), 0.6f);
		Objective = TEXT("Music playing... walk around. When it stops, form the announced group.");
		PhaseTimer = 6.0f;
		break;
	case EArenaGame::Recruiter:
		TimeLeft = 120; Stage = 0;
		Announce(TEXT("Bread, or a lottery ticket?"), TEXT("VO_Recruiter"));
		Objective = TEXT("Press E = take the BREAD. Press Q = take the LOTTERY ticket.");
		SubLine = TEXT("Recruiter tasks: Bread/Lottery, then RPS Minus One, then Roulette (chance).");
		break;
	default:
		TimeLeft = 0;
		break;
	}
}

void AArenaGameMode::TickRedLight(float Dt)
{
	AArenaCharacter* P = PlayerChar();
	PhaseTimer -= Dt;
	if (PhaseTimer <= 0.0f)
	{
		bGreenLight = !bGreenLight;
		if (bGreenLight)
		{
			PhaseTimer = FMath::RandRange(2.6f, 4.6f);
			Announce(TEXT("Green Light"), TEXT("VO_GreenLight"));
			PlaySfx(TEXT("MUS_DollMusicBox"), 0.85f);
			if (Doll) Doll->SetHeadYaw(0.0f); // faces away
			for (const TObjectPtr<AArenaNPC>& N : Npcs)
			{
				if (!N->bAlive) continue;
				FVector T = N->GetActorLocation();
				T.X += FMath::RandRange(500.0f, 950.0f);
				T.Y += FMath::RandRange(-120.0f, 120.0f);
				N->MoveTarget = T; N->bHasMoveTarget = true;
			}
		}
		else
		{
			PhaseTimer = FMath::RandRange(2.0f, 3.4f);
			Announce(TEXT("Red Light"), TEXT("VO_RedLight"));
			if (Doll) Doll->SetHeadYaw(180.0f); // faces players
			GraceTimer = 0.45f; // fair grace period to stop
			for (const TObjectPtr<AArenaNPC>& N : Npcs) N->bHasMoveTarget = false;
			// Some NPCs fail to freeze: stylized elimination + prize pool (story: 255 out in S1)
			int32 Fail = FMath::RandRange(1, 4);
			int32 Done = 0;
			for (const TObjectPtr<AArenaNPC>& N : Npcs)
			{
				if (Done >= Fail) break;
				if (N->bAlive && FMath::RandRange(0.0f, 1.0f) < 0.35f)
				{
					N->EliminateStylized(); Done++;
				}
			}
			if (Done > 0)
			{
				EliminateSimulated(FMath::RandRange(6, 18), false);
				Announce(TEXT("Red Light - movement detected. Players eliminated."), TEXT("VO_Eliminated"));
				SubLine = FString::Printf(TEXT("Alive %d. Prize pool %s. Freeze!"), AliveCount, *PrizeText());
			}
		}
	}
	if (!bGreenLight && GraceTimer > 0.0f) GraceTimer -= Dt;
	if (!bGreenLight && GraceTimer <= 0.0f && P && bPlayerAlive)
	{
		float Speed = P->GetVelocity().Size2D();
		if (Speed > 90.0f)
		{
			EliminatePlayer(TEXT("Movement detected on Red Light. Player 456 eliminated."));
			return;
		}
	}
	if (P && P->GetActorLocation().X >= FinishX)
	{
		EliminateSimulated(40, true); // rest of the field thins out
		PassGame(TEXT("You crossed the finish line. You passed Red Light, Green Light."));
	}
}

void AArenaGameMode::TickMiniGames(float Dt)
{
	APlayerController* C = PC();
	AArenaCharacter* P = PlayerChar();
	bool EDown = C && C->IsInputKeyDown(EKeys::E);
	bool EPressed = KeyPressed(EKeys::E);
	bool QPressed = KeyPressed(EKeys::Q);
	bool APressed = KeyPressed(EKeys::A);
	bool DPressed = KeyPressed(EKeys::D);
	PhaseTimer += Dt;

	switch (CurrentGame)
	{
	case EArenaGame::Ddakji:
	{
		MeterA = 0.5f + 0.5f * FMath::Sin(PhaseTimer * 3.2f);
		if (EPressed)
		{
			PlaySfx(TEXT("SFX_DdakjiSlap"), 0.9f);
			if (MeterA >= 0.55f && MeterA <= 0.88f)
			{
				Score++;
				SubLine = FString::Printf(TEXT("Tile flipped! %d / %d"), Score, TargetScore);
				PlaySfx(TEXT("SFX_Chime"), 0.7f);
				if (Score >= TargetScore) PassGame(TEXT("You flipped the tile. You receive the invitation card."));
			}
			else
			{
				SubLine = TEXT("Missed. The tile did not flip. Try again in the zone.");
				PlaySfx(TEXT("SFX_Buzzer"), 0.5f);
			}
		}
		break;
	}
	case EArenaGame::Dalgona:
	{
		if (EDown)
		{
			ValueA = FMath::Min(1.0f, ValueA + Dt * 0.045f);       // carved
			ValueB = FMath::Min(1.0f, ValueB + Dt * 0.16f);        // crack risk rises
			if (FMath::RandRange(0.0f, 1.0f) < Dt * 2.0f) PlaySfx(TEXT("SFX_GlassCrack"), 0.35f);
		}
		else
		{
			ValueB = FMath::Max(0.0f, ValueB - Dt * 0.35f);
		}
		MeterA = ValueA; MeterB = ValueB;
		if (ValueB >= 1.0f)
		{
			PlaySfx(TEXT("SFX_GlassCrack"), 1.0f);
			EliminatePlayer(TEXT("The dalgona cracked. Player eliminated."));
		}
		else if (ValueA >= 1.0f)
		{
			EliminateSimulated(79, true); // story: 79 out, 108 remain (scaled by alive count)
			PassGame(TEXT("Umbrella carved clean. You passed Dalgona."));
		}
		break;
	}
	case EArenaGame::TugOfWar:
	{
		ValueA -= Dt * 0.035f; // enemy team pulls
		if (EPressed)
		{
			ValueA += 0.045f;
			PlaySfx(TEXT("SFX_RopeCreak"), 0.6f);
		}
		ValueA = FMath::Clamp(ValueA, 0.0f, 1.0f);
		MeterA = ValueA;
		// Teammates lean with the rope
		for (int32 i = 0; i < FMath::Min(10, Npcs.Num()); ++i)
			if (Npcs[i]->bAlive) Npcs[i]->SetActorRotation(FRotator(0, 0, (ValueA - 0.5f) * -18.0f));
		if (ValueA >= 0.98f)
		{
			EliminateSimulated(40, true);
			PassGame(TEXT("Your team pulled them over. You passed Tug of War."));
		}
		else if (ValueA <= 0.02f)
		{
			EliminatePlayer(TEXT("Your team was pulled over the edge. Player eliminated."));
		}
		break;
	}
	case EArenaGame::Marbles:
	{
		if (EPressed || QPressed)
		{
			int32 Hidden = FMath::RandRange(1, 5);
			bool bOdd = (Hidden % 2) == 1;
			bool bGuessOdd = EPressed;
			PlaySfx(TEXT("SFX_MarbleClick"), 0.9f);
			if (bOdd == bGuessOdd)
			{
				int32 Win = FMath::Min(Hidden, 20 - Score);
				Score += Win;
				SubLine = FString::Printf(TEXT("Correct! Hidden %d. You have %d, partner has %d."), Hidden, Score, 20 - Score);
				PlaySfx(TEXT("SFX_Chime"), 0.6f);
			}
			else
			{
				int32 Lose = FMath::Min(Hidden, Score);
				Score -= Lose;
				SubLine = FString::Printf(TEXT("Wrong. Hidden %d. You have %d, partner has %d."), Hidden, Score, 20 - Score);
				PlaySfx(TEXT("SFX_Buzzer"), 0.5f);
			}
			if (Score >= 20)
			{
				EliminateSimulated(20, true);
				PassGame(TEXT("You won all the marbles. You passed Marbles."));
			}
			else if (Score <= 0)
			{
				EliminatePlayer(TEXT("You lost all your marbles. Player eliminated."));
			}
		}
		break;
	}
	case EArenaGame::GlassBridge:
	{
		if (APressed || DPressed)
		{
			// Deterministic-but-hidden pattern per step so a retry can learn it.
			bool bLeftSafe = (((Score + 1) * 2654435761u) >> 13) % 2 == 0;
			bool bChoseLeft = APressed;
			PlaySfx(TEXT("SFX_Footstep"), 0.8f);
			if (bChoseLeft == bLeftSafe)
			{
				Score++;
				PlaySfx(TEXT("SFX_Chime"), 0.55f);
				SubLine = FString::Printf(TEXT("Tempered glass. Step %d / 18."), Score);
				if (P) P->SetActorLocation(FVector(-2200 + Score * 260.0f, bChoseLeft ? 2100 : 2450, 430));
				if (Score >= 18)
				{
					EliminateSimulated(13, true);
					PassGame(TEXT("You crossed the glass bridge. Finalist!"));
				}
			}
			else
			{
				PlaySfx(TEXT("SFX_GlassCrack"), 1.0f);
				EliminatePlayer(TEXT("Normal glass. It broke. Player eliminated."));
			}
		}
		break;
	}
	case EArenaGame::FinalSquid:
	{
		if (Defender && P && bPlayerAlive)
		{
			FVector To = P->GetActorLocation() - Defender->GetActorLocation(); To.Z = 0;
			Defender->MoveTarget = P->GetActorLocation();
			Defender->bHasMoveTarget = true;
			Defender->MoveSpeed = 360.0f;
			if (To.Size() < 130.0f)
			{
				EliminatePlayer(TEXT("Defender pushed you out of the court. Player eliminated."));
				break;
			}
			if (P->GetActorLocation().X >= FinishX)
			{
				PrizePoolWon = 45600000000LL;
				Announce(TEXT("You reached the head of the squid. Winner!"), TEXT("VO_FrontMan_Winner"));
				PlaySfx(TEXT("SFX_PrizeDing"), 1.0f);
				CurrentGame = EArenaGame::Ended;
				Objective = TEXT("WINNER - 45,600,000,000 won. Press Esc for menu.");
				SubLine = TEXT("You may propose stopping the game to save the other finalist.");
			}
		}
		break;
	}
	case EArenaGame::Pentathlon:
	{
		// 5 stations: Ddakji, Flying Stone, Gonggi, Spinning Top, Jegi x5
		static const TCHAR* Names[] = { TEXT("Ddakji"), TEXT("Flying Stone"), TEXT("Gonggi"), TEXT("Spinning Top"), TEXT("Jegi (kick x5)") };
		MeterA = (Stage + Score / 5.0f) / 5.0f;
		if (Stage < 4)
		{
			float Zone = 0.5f + 0.5f * FMath::Sin(PhaseTimer * (2.6f + Stage * 0.5f));
			SubLine = FString::Printf(TEXT("Station %d/5 %s - press E when bar is high. Power %.2f"), Stage + 1, Names[Stage], Zone);
			MeterB = Zone; MeterBLabel = TEXT("Timing - press E above 0.65");
			if (EPressed)
			{
				PlaySfx(Stage == 0 ? TEXT("SFX_DdakjiSlap") : TEXT("SFX_MarbleClick"), 0.8f);
				if (Zone >= 0.65f)
				{
					Stage++; Score = 0;
					PlaySfx(TEXT("SFX_Chime"), 0.7f);
					if (Stage < 5) Objective = FString::Printf(TEXT("Station %d/5 %s."), Stage + 1, Names[Stage]);
				}
				else SubLine = TEXT("Missed the timing. Team shuffles back. Try again.");
			}
		}
		else
		{
			MeterBLabel = TEXT("");
			SubLine = FString::Printf(TEXT("Jegi kicks: %d / 5 - press E each kick, do not drop it!"), Score);
			if (EPressed)
			{
				Score++;
				PlaySfx(TEXT("SFX_Footstep"), 0.7f);
				if (Score >= 5)
				{
					EliminateSimulated(60, true);
					PassGame(TEXT("All five stations complete. Your team passed the Pentathlon."));
				}
			}
		}
		break;
	}
	case EArenaGame::Mingle:
	{
		static const int32 Numbers[] = { 10, 4, 3, 6, 2 }; // story rounds
		if (Stage == 0)
		{
			if (PhaseTimer > 6.0f)
			{
				Stage = 1; PhaseTimer = 0; Score = 0;
				int32 N = Numbers[FMath::RandRange(0, 4)];
				ValueA = (float)N;
				Announce(FString::Printf(TEXT("Mingle! Form a group of %d!"), N), TEXT("VO_MingleNumber"));
				Objective = FString::Printf(TEXT("Group of %d: press E to invite a player, Q to enter a room and lock."), N);
				SubLine = TEXT("Your group: 1 (just you). Invite exactly the right number, then Q.");
				PlaySfx(TEXT("SFX_Buzzer"), 0.7f);
				TimeLeft = FMath::Min(TimeLeft, 30.0f);
			}
		}
		else
		{
			int32 Need = (int32)ValueA;
			if (EPressed)
			{
				Score++;
				PlaySfx(TEXT("SFX_Footstep"), 0.6f);
				SubLine = FString::Printf(TEXT("Your group: %d / %d. Q = enter room and lock the door."), 1 + Score, Need);
			}
			if (QPressed)
			{
				PlaySfx(TEXT("SFX_DoorLock"), 0.9f);
				if (1 + Score == Need)
				{
					EliminateSimulated(55, true);
					PassGame(TEXT("Correct group, door locked. You passed Mingle."));
				}
				else
				{
					EliminatePlayer(TEXT("Wrong number in the room. Player eliminated."));
				}
			}
		}
		break;
	}
	case EArenaGame::Recruiter:
	{
		if (Stage == 0 && (EPressed || QPressed))
		{
			SubLine = EPressed ? TEXT("You took the bread. A humble, safe choice.")
				: TEXT("You took the lottery ticket. Most people do.");
			Stage = 1;
			Announce(TEXT("Rock, paper, scissors, minus one."), TEXT("VO_RPS"));
			Objective = TEXT("RPS Minus One: press E = keep ROCK, Q = keep PAPER. (Scissors is removed)");
		}
		else if (Stage == 1 && (EPressed || QPressed))
		{
			// Recruiter keeps scissors or rock; simple fair outcome table.
			bool bYouRock = EPressed;
			bool bHeScissors = FMath::RandBool();
			bool bYouWin = (bYouRock && bHeScissors) || (!bYouRock && !bHeScissors);
			Stage = 2;
			SubLine = bYouWin ? TEXT("You won the hand. The recruiter smiles.")
				: TEXT("You lost the hand. Now the roulette.");
			Announce(TEXT("One chamber. One chance."), TEXT("VO_Roulette"));
			Objective = TEXT("Russian Roulette (non-graphic chance): E = spin the chamber first, Q = do not spin.");
			PlaySfx(TEXT("SFX_Heartbeat"), 0.8f);
		}
		else if (Stage == 2 && (EPressed || QPressed))
		{
			// Spinning resets to 1/6; not spinning keeps the known-safe sequence in this loop.
			bool bSpin = EPressed;
			bool bSafe = bSpin ? (FMath::RandRange(1, 6) != 1) : true;
			if (bSafe)
			{
				PassGame(TEXT("Click. Empty chamber. You survived the recruiter tasks."));
			}
			else
			{
				EliminatePlayer(TEXT("The chamber was not empty. Player eliminated."));
			}
		}
		break;
	}
	default:
		break;
	}
}
