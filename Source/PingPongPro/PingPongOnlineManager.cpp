#include "PingPongOnlineManager.h"
#include "PingPongBall.h"
#include "PingPongPaddle.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/Guid.h"

APingPongOnlineManager::APingPongOnlineManager()
{
	PrimaryActorTick.TickInterval = 0.033f; // ~30 FPS for broadcast
	PrimaryActorTick.bCanEverTick = true;
}

void APingPongOnlineManager::BeginPlay()
{
	Super::BeginPlay();

	// Auto-find game actors if not set
	if (!Ball)
	{
		TArray<AActor*> FoundActors;
		UGameplayStatics::GetAllActorsOfClass(GetWorld(), APingPongBall::StaticClass(), FoundActors);
		if (FoundActors.Num() > 0)
		{
			Ball = Cast<APingPongBall>(FoundActors[0]);
		}
	}

	if (!Paddle1 || !Paddle2)
	{
		TArray<AActor*> FoundActors;
		UGameplayStatics::GetAllActorsOfClass(GetWorld(), APingPongPaddle::StaticClass(), FoundActors);
		if (FoundActors.Num() >= 2)
		{
			Paddle1 = Cast<APingPongPaddle>(FoundActors[0]);
			Paddle2 = Cast<APingPongPaddle>(FoundActors[1]);
		}
	}

	GenerateStreamID();
	UE_LOG(LogTemp, Warning, TEXT("Online Manager initialized - Stream ID: %s"), *StreamID);
}

void APingPongOnlineManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!bStreamingEnabled)
		return;

	// Update broadcast timer
	BroadcastTimer += DeltaTime;

	if (BroadcastTimer >= (1.0f / BroadcastRate))
	{
		BroadcastGameState();
		BroadcastTimer = 0.f;
	}
}

void APingPongOnlineManager::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (bStreamingEnabled)
	{
		StopStreaming();
	}
	Super::EndPlay(EndPlayReason);
}

void APingPongOnlineManager::GenerateStreamID()
{
	StreamID = FGuid::NewGuid().ToString().Left(12);
	StreamURL = FString::Printf(TEXT("https://stream.pingpongpro.com/watch/%s"), *StreamID);
}

void APingPongOnlineManager::UpdateGameState()
{
	CurrentGameState.Timestamp = GetWorld()->GetTimeSeconds();

	if (Ball)
	{
		CurrentGameState.BallLocation = Ball->GetActorLocation();
		// Get velocity if ball has physics
		if (UPrimitiveComponent* Primitive = Cast<UPrimitiveComponent>(Ball->GetRootComponent()))
		{
			CurrentGameState.BallVelocity = Primitive->GetComponentVelocity();
		}
	}

	if (Paddle1)
	{
		CurrentGameState.Paddle1Location = Paddle1->GetActorLocation();
	}

	if (Paddle2)
	{
		CurrentGameState.Paddle2Location = Paddle2->GetActorLocation();
	}

	CurrentGameState.Score1 = CurrentScore1;
	CurrentGameState.Score2 = CurrentScore2;
}

void APingPongOnlineManager::BroadcastGameState()
{
	if (ActiveSpectators.Num() == 0)
		return;

	UpdateGameState();

	// Log for debugging
	UE_LOG(LogTemp, Verbose, TEXT("Broadcasting game state to %d spectators - Ball: %s"),
		ActiveSpectators.Num(), *CurrentGameState.BallLocation.ToString());
}

void APingPongOnlineManager::AddSpectator(const FString& SpectatorName)
{
	if (ActiveSpectators.Contains(SpectatorName))
	{
		UE_LOG(LogTemp, Warning, TEXT("Spectator %s already in watch list"), *SpectatorName);
		return;
	}

	ActiveSpectators.Add(SpectatorName);
	UE_LOG(LogTemp, Warning, TEXT("Spectator %s joined - Total: %d"), *SpectatorName, ActiveSpectators.Num());
}

void APingPongOnlineManager::RemoveSpectator(const FString& SpectatorName)
{
	if (ActiveSpectators.Remove(SpectatorName) > 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("Spectator %s left - Remaining: %d"), *SpectatorName, ActiveSpectators.Num());
	}
}

void APingPongOnlineManager::GetSpectatorNames(TArray<FString>& OutNames) const
{
	OutNames = ActiveSpectators;
}

void APingPongOnlineManager::StartStreaming()
{
	if (bStreamingEnabled)
	{
		UE_LOG(LogTemp, Warning, TEXT("Streaming already active at: %s"), *StreamURL);
		return;
	}

	bStreamingEnabled = true;
	GenerateStreamID();

	UE_LOG(LogTemp, Warning, TEXT("=== STREAMING STARTED ==="));
	UE_LOG(LogTemp, Warning, TEXT("Stream URL: %s"), *StreamURL);
	UE_LOG(LogTemp, Warning, TEXT("Stream ID: %s"), *StreamID);
	UE_LOG(LogTemp, Warning, TEXT("Server: %s"), *StreamingServerAddress);
	UE_LOG(LogTemp, Warning, TEXT("======================="));
}

void APingPongOnlineManager::StopStreaming()
{
	if (!bStreamingEnabled)
	{
		return;
	}

	bStreamingEnabled = false;
	ActiveSpectators.Empty();

	UE_LOG(LogTemp, Warning, TEXT("=== STREAMING STOPPED ==="));
	UE_LOG(LogTemp, Warning, TEXT("Stream ID: %s (archived)"), *StreamID);
	UE_LOG(LogTemp, Warning, TEXT("Total spectators watched: %d"), GetSpectatorCount());
	UE_LOG(LogTemp, Warning, TEXT("======================"));
}

void APingPongOnlineManager::SetStreamingServer(const FString& ServerAddress)
{
	StreamingServerAddress = ServerAddress;
	UE_LOG(LogTemp, Warning, TEXT("Streaming server set to: %s"), *StreamingServerAddress);
}
