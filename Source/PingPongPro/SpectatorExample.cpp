#include "SpectatorExample.h"
#include "Kismet/GameplayStatics.h"

ASpectatorExample::ASpectatorExample()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.TickInterval = 0.5f;
}

void ASpectatorExample::BeginPlay()
{
	Super::BeginPlay();

	// Find the online manager
	TArray<AActor*> FoundActors;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), APingPongOnlineManager::StaticClass(), FoundActors);

	if (FoundActors.Num() > 0)
	{
		OnlineManager = Cast<APingPongOnlineManager>(FoundActors[0]);
		if (OnlineManager)
		{
			UE_LOG(LogTemp, Warning, TEXT("=== SPECTATOR SYSTEM EXAMPLE ==="));
			UE_LOG(LogTemp, Warning, TEXT("Online Manager found!"));
			UE_LOG(LogTemp, Warning, TEXT("================================"));
		}
	}
}

void ASpectatorExample::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!OnlineManager || !OnlineManager->IsStreamingActive())
		return;

	// Simulate game updates
	GameTimer += DeltaTime;
	if (GameTimer >= 1.f)
	{
		SimulateGameplay();
		GameTimer = 0.f;
	}
}

void ASpectatorExample::StartGameBroadcast()
{
	if (!OnlineManager)
	{
		UE_LOG(LogTemp, Error, TEXT("Online Manager not found!"));
		return;
	}

	// Set streaming server
	OnlineManager->SetStreamingServer(TEXT("https://stream.pingpongpro.com"));

	// Start broadcasting
	OnlineManager->StartStreaming();

	UE_LOG(LogTemp, Warning, TEXT("\n=== BROADCAST STARTED ==="));
	UE_LOG(LogTemp, Warning, TEXT("Stream URL: %s"), *OnlineManager->GetStreamURL());
	UE_LOG(LogTemp, Warning, TEXT("Share this URL with spectators!"));
	UE_LOG(LogTemp, Warning, TEXT("========================\n"));

	// Automatically add test spectators after 2 seconds
	FTimerHandle TimerHandle;
	GetWorld()->GetTimerManager().SetTimer(
		TimerHandle,
		this,
		&ASpectatorExample::AddTestSpectators,
		2.f,
		false
	);
}

void ASpectatorExample::AddTestSpectators()
{
	if (!OnlineManager)
		return;

	// Simulate spectators joining
	OnlineManager->AddSpectator(TEXT("StreamViewer_001"));
	OnlineManager->AddSpectator(TEXT("CasualFan_42"));
	OnlineManager->AddSpectator(TEXT("TwitchChatter"));
	OnlineManager->AddSpectator(TEXT("ProPlayer_Elite"));
	OnlineManager->AddSpectator(TEXT("RandomSpectator"));

	UE_LOG(LogTemp, Warning, TEXT("Added 5 test spectators!"));
}

void ASpectatorExample::SimulateGameplay()
{
	if (!OnlineManager)
		return;

	// Simulate changing scores randomly
	if (FMath::Rand() % 3 == 0)
	{
		if (FMath::Rand() % 2 == 0)
		{
			OnlineManager->CurrentScore1++;
		}
		else
		{
			OnlineManager->CurrentScore2++;
		}
		RallyCount++;
	}

	// Update game state
	OnlineManager->CurrentScore1 = FMath::Clamp(OnlineManager->CurrentScore1, 0, 21);
	OnlineManager->CurrentScore2 = FMath::Clamp(OnlineManager->CurrentScore2, 0, 21);

	// Broadcast to spectators
	OnlineManager->BroadcastGameState();
}

void ASpectatorExample::LogSpectatorInfo()
{
	if (!OnlineManager)
		return;

	TArray<FString> SpectatorNames;
	OnlineManager->GetSpectatorNames(SpectatorNames);

	UE_LOG(LogTemp, Warning, TEXT("\n=== SPECTATOR INFO ==="));
	UE_LOG(LogTemp, Warning, TEXT("Active Spectators: %d"), SpectatorNames.Num());
	UE_LOG(LogTemp, Warning, TEXT("Stream Status: %s"), OnlineManager->IsStreamingActive() ? TEXT("ACTIVE") : TEXT("INACTIVE"));
	UE_LOG(LogTemp, Warning, TEXT("Scores: %d - %d"), OnlineManager->CurrentScore1, OnlineManager->CurrentScore2);
	UE_LOG(LogTemp, Warning, TEXT("Rally Count: %d"), RallyCount);

	for (const FString& Name : SpectatorNames)
	{
		UE_LOG(LogTemp, Warning, TEXT("  ✓ %s"), *Name);
	}

	UE_LOG(LogTemp, Warning, TEXT("======================\n"));
}

void ASpectatorExample::StopBroadcast()
{
	if (!OnlineManager)
		return;

	OnlineManager->StopStreaming();

	UE_LOG(LogTemp, Warning, TEXT("\n=== BROADCAST STOPPED ==="));
	UE_LOG(LogTemp, Warning, TEXT("Stream archived successfully"));
	UE_LOG(LogTemp, Warning, TEXT("Final Score: %d - %d"), OnlineManager->CurrentScore1, OnlineManager->CurrentScore2);
	UE_LOG(LogTemp, Warning, TEXT("=========================\n"));
}

void ASpectatorExample::OnGameStateUpdated(const FGameStatePacket& GameState)
{
	// This is called whenever the game state is broadcast
}

void ASpectatorExample::OnSpectatorJoined(const FString& SpectatorName, int32 Count)
{
	UE_LOG(LogTemp, Warning, TEXT("👁 %s joined the stream! (Total: %d)"), *SpectatorName, Count);
}
