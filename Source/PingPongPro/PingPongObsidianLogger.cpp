#include "PingPongObsidianLogger.h"
#include "Misc/DateTime.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "HAL/FileManager.h"

APingPongObsidianLogger::APingPongObsidianLogger()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.TickInterval = 1.0f;
}

void APingPongObsidianLogger::BeginPlay()
{
	Super::BeginPlay();

	if (bEnableLogging)
	{
		StartGameLog();
	}
}

void APingPongObsidianLogger::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void APingPongObsidianLogger::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);

	if (bEnableLogging)
	{
		EndGameLog();
	}
}

void APingPongObsidianLogger::StartGameLog()
{
	GameStartTime = FDateTime::Now();
	CurrentGameLogFile = LogPath + TEXT("PingPong_Game_") + GameStartTime.ToString(TEXT("%Y%m%d_%H%M%S")) + TEXT(".md");

	GameLogContent = TEXT("# Ping Pong Pro Game Log\n\n");
	GameLogContent += TEXT("**Start Time:** ") + GameStartTime.ToString(TEXT("%Y-%m-%d %H:%M:%S")) + TEXT("\n\n");
	GameLogContent += TEXT("## Game Progress\n\n");

	UE_LOG(LogTemp, Warning, TEXT("Game log started: %s"), *CurrentGameLogFile);
}

void APingPongObsidianLogger::EndGameLog()
{
	FDateTime GameEndTime = FDateTime::Now();
	FTimespan GameDuration = GameEndTime - GameStartTime;

	GameLogContent += FString::Printf(TEXT("\n## Game Summary\n\n"));
	GameLogContent += TEXT("**End Time:** ") + GameEndTime.ToString(TEXT("%Y-%m-%d %H:%M:%S")) + TEXT("\n");
	GameLogContent += FString::Printf(TEXT("**Duration:** %02d:%02d\n"), (int32)GameDuration.GetTotalSeconds() / 60, (int32)GameDuration.GetTotalSeconds() % 60);

	if (!FPaths::DirectoryExists(LogPath))
	{
		IFileManager::Get().MakeDirectory(*LogPath, true);
	}

	bool bSuccess = FFileHelper::SaveStringToFile(GameLogContent, *CurrentGameLogFile);

	if (bSuccess)
	{
		UE_LOG(LogTemp, Warning, TEXT("Game log successfully written to: %s"), *CurrentGameLogFile);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to write game log to: %s"), *CurrentGameLogFile);
	}

	UE_LOG(LogTemp, Warning, TEXT("Game log ended. Duration: %d seconds"), (int32)GameDuration.GetTotalSeconds());
}

void APingPongObsidianLogger::LogGameState(int32 Score1, int32 Score2)
{
	if (!bEnableLogging) return;

	FDateTime CurrentTime = FDateTime::Now();
	FTimespan ElapsedTime = CurrentTime - GameStartTime;
	FString TimeString = FString::Printf(TEXT("[%02d:%02d]"), (int32)ElapsedTime.GetTotalSeconds() / 60, (int32)ElapsedTime.GetTotalSeconds() % 60);
	GameLogContent += FString::Printf(TEXT("- %s AI1: %d | AI2: %d\n"), *TimeString, Score1, Score2);

	UE_LOG(LogTemp, Log, TEXT("Game State - Score1: %d | Score2: %d"), Score1, Score2);
}
