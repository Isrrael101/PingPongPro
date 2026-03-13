#include "PingPongGameMode.h"
#include "PingPongBall.h"
#include "PingPongPaddle.h"
#include "PingPongArena.h"
#include "PingPongHUD.h"
#include "PingPongSpectatorPawn.h"
#include "PingPongObsidianLogger.h"
#include "PingPongAudioManager.h"
#include "Engine/World.h"
#include "DrawDebugHelpers.h"

APingPongGameMode::APingPongGameMode()
{
	PrimaryActorTick.bCanEverTick = true;

	// Use SpectatorPawn so middle-mouse orbit camera works
	DefaultPawnClass = APingPongSpectatorPawn::StaticClass();

	// Use our custom HUD for score display
	HUDClass = APingPongHUD::StaticClass();
}

void APingPongGameMode::BeginPlay()
{
	Super::BeginPlay();

	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	// Spawn arena (floor, walls, lights, ceiling, LED strips, barriers, scoreboards)
	GetWorld()->SpawnActor<APingPongArena>(
		APingPongArena::StaticClass(),
		FVector::ZeroVector, FRotator::ZeroRotator, SpawnParams);

	// Spawn audio manager
	AudioManager = GetWorld()->SpawnActor<APingPongAudioManager>(
		APingPongAudioManager::StaticClass(),
		FVector::ZeroVector, FRotator::ZeroRotator, SpawnParams);

	// Spawn ball
	Ball = GetWorld()->SpawnActor<APingPongBall>(
		APingPongBall::StaticClass(),
		FVector(0.f, 0.f, 100.f), FRotator::ZeroRotator, SpawnParams);

	// Spawn paddles - both set to Extreme difficulty (professional AI)
	Paddle1 = GetWorld()->SpawnActor<APingPongPaddle>(
		APingPongPaddle::StaticClass(),
		FVector(-2000.f, 0.f, 100.f), FRotator::ZeroRotator, SpawnParams);

	Paddle2 = GetWorld()->SpawnActor<APingPongPaddle>(
		APingPongPaddle::StaticClass(),
		FVector(2000.f, 0.f, 100.f), FRotator::ZeroRotator, SpawnParams);

	// Wire up references
	if (Paddle1)
	{
		Paddle1->GameMode = this;
		Paddle1->Difficulty = EDifficulty::Extreme;
	}
	if (Paddle2)
	{
		Paddle2->GameMode = this;
		Paddle2->SetIsPlayer2(true);
		Paddle2->Difficulty = EDifficulty::Extreme;
	}

	// Spawn Obsidian logger
	Logger = GetWorld()->SpawnActor<APingPongObsidianLogger>(
		APingPongObsidianLogger::StaticClass(),
		FVector::ZeroVector, FRotator::ZeroRotator, SpawnParams);

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Green, TEXT("PING PONG PRO - Game Started! (Professional AI)"));
	}
	UE_LOG(LogTemp, Warning, TEXT("PingPong Game Started! Arena, Ball and 2 PRO AI Paddles spawned."));
}

void APingPongGameMode::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	CheckScore();
	CheckRally();
	DrawDebugGame();
}

void APingPongGameMode::CheckScore()
{
	if (!Ball) return;

	float BallX = Ball->GetActorLocation().X;

	if (BallX < -2400.f)
	{
		Score2++;
		UE_LOG(LogTemp, Warning, TEXT("AI 2 scores! %d - %d"), Score1, Score2);
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(1, 3.f, FColor::Red,
				FString::Printf(TEXT("AI 2 SCORES! %d - %d"), Score1, Score2));
		}
		if (Logger) { Logger->LogGameState(Score1, Score2); }

		// Play score sound + whistle
		if (AudioManager)
		{
			AudioManager->PlayScoreSound();
		}

		bRallyTensionPlayed = false;
		Ball->ResetBall();

		// Play whistle for new serve after short delay
		if (AudioManager)
		{
			AudioManager->PlayWhistleSound();
		}
	}
	else if (BallX > 2400.f)
	{
		Score1++;
		UE_LOG(LogTemp, Warning, TEXT("AI 1 scores! %d - %d"), Score1, Score2);
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(1, 3.f, FColor::Blue,
				FString::Printf(TEXT("AI 1 SCORES! %d - %d"), Score1, Score2));
		}
		if (Logger) { Logger->LogGameState(Score1, Score2); }

		// Play score sound + whistle
		if (AudioManager)
		{
			AudioManager->PlayScoreSound();
		}

		bRallyTensionPlayed = false;
		Ball->ResetBall();

		// Play whistle for new serve
		if (AudioManager)
		{
			AudioManager->PlayWhistleSound();
		}
	}
}

void APingPongGameMode::CheckRally()
{
	if (!Ball || !AudioManager) return;

	int32 CurrentRally = Ball->RallyCount;

	// Play rally tension sound when rally gets intense (6+ hits)
	if (CurrentRally >= 6 && !bRallyTensionPlayed)
	{
		AudioManager->PlayRallyTensionSound();
		bRallyTensionPlayed = true;
	}

	// Play crowd cheer on spectacular rallies (10+ hits)
	if (CurrentRally >= 10 && CurrentRally != LastRallyCount && (CurrentRally % 5 == 0))
	{
		AudioManager->PlayCrowdCheerSound();
	}

	LastRallyCount = CurrentRally;
}

void APingPongGameMode::DrawDebugGame()
{
	UWorld* World = GetWorld();
	if (!World) return;

	// Draw arena boundaries (green lines)
	DrawDebugBox(World, FVector(0.f, 0.f, 100.f), FVector(2200.f, 3200.f, 10.f), FColor::Green, false, -1.f, 0, 5.f);

	// Draw top/bottom walls
	DrawDebugBox(World, FVector(0.f, 3250.f, 100.f), FVector(2200.f, 50.f, 200.f), FColor::White, false, -1.f, 0, 3.f);
	DrawDebugBox(World, FVector(0.f, -3250.f, 100.f), FVector(2200.f, 50.f, 200.f), FColor::White, false, -1.f, 0, 3.f);

	// Draw ball (yellow sphere)
	if (Ball)
	{
		DrawDebugSphere(World, Ball->GetActorLocation(), 30.f, 12, FColor::Yellow, false, -1.f, 0, 4.f);
	}

	// Draw paddles (blue and red boxes)
	if (Paddle1)
	{
		DrawDebugBox(World, Paddle1->GetActorLocation(), FVector(25.f, 100.f, 150.f), FColor::Blue, false, -1.f, 0, 4.f);
	}
	if (Paddle2)
	{
		DrawDebugBox(World, Paddle2->GetActorLocation(), FVector(25.f, 100.f, 150.f), FColor::Red, false, -1.f, 0, 4.f);
	}

	// Draw score on screen
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(0, 0.f, FColor::Yellow,
			FString::Printf(TEXT("AI 1: %d  |  AI 2: %d"), Score1, Score2));
	}
}
