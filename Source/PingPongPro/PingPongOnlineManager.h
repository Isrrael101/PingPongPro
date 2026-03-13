#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Containers/List.h"
#include "PingPongOnlineManager.generated.h"

class APingPongBall;
class APingPongPaddle;

/**
 * Online spectator data packet - sent to spectators watching live
 */
USTRUCT(BlueprintType)
struct FGameStatePacket
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite)
	FVector BallLocation = FVector::ZeroVector;

	UPROPERTY(BlueprintReadWrite)
	FVector BallVelocity = FVector::ZeroVector;

	UPROPERTY(BlueprintReadWrite)
	FVector Paddle1Location = FVector::ZeroVector;

	UPROPERTY(BlueprintReadWrite)
	FVector Paddle2Location = FVector::ZeroVector;

	UPROPERTY(BlueprintReadWrite)
	int32 Score1 = 0;

	UPROPERTY(BlueprintReadWrite)
	int32 Score2 = 0;

	UPROPERTY(BlueprintReadWrite)
	float Timestamp = 0.f;

	UPROPERTY(BlueprintReadWrite)
	int32 RallyCount = 0;
};

/**
 * Online multiplayer manager - handles spectator streaming and online features
 */
UCLASS()
class PINGPONGPRO_API APingPongOnlineManager : public AActor
{
	GENERATED_BODY()

public:
	APingPongOnlineManager();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	// === SPECTATOR SYSTEM ===

	/** Broadcast current game state to all spectators */
	UFUNCTION(BlueprintCallable, Category = "Online|Spectator")
	void BroadcastGameState();

	/** Add a new spectator watching this game */
	UFUNCTION(BlueprintCallable, Category = "Online|Spectator")
	void AddSpectator(const FString& SpectatorName);

	/** Remove a spectator */
	UFUNCTION(BlueprintCallable, Category = "Online|Spectator")
	void RemoveSpectator(const FString& SpectatorName);

	/** Get number of active spectators */
	UFUNCTION(BlueprintCallable, Category = "Online|Spectator")
	int32 GetSpectatorCount() const { return ActiveSpectators.Num(); }

	/** Get list of spectator names */
	UFUNCTION(BlueprintCallable, Category = "Online|Spectator")
	void GetSpectatorNames(TArray<FString>& OutNames) const;

	/** Check if streaming is active */
	UFUNCTION(BlueprintCallable, Category = "Online|Spectator")
	bool IsStreamingActive() const { return bStreamingEnabled; }

	/** Start live streaming */
	UFUNCTION(BlueprintCallable, Category = "Online|Spectator")
	void StartStreaming();

	/** Stop live streaming */
	UFUNCTION(BlueprintCallable, Category = "Online|Spectator")
	void StopStreaming();

	/** Set streaming server address */
	UFUNCTION(BlueprintCallable, Category = "Online|Config")
	void SetStreamingServer(const FString& ServerAddress);

	/** Get stream URL */
	UFUNCTION(BlueprintCallable, Category = "Online|Info")
	FString GetStreamURL() const { return StreamURL; }

	// === GAME REFERENCES ===

	UPROPERTY(BlueprintReadWrite, Category = "Game")
	APingPongBall* Ball = nullptr;

	UPROPERTY(BlueprintReadWrite, Category = "Game")
	APingPongPaddle* Paddle1 = nullptr;

	UPROPERTY(BlueprintReadWrite, Category = "Game")
	APingPongPaddle* Paddle2 = nullptr;

	UPROPERTY(BlueprintReadWrite, Category = "Game")
	int32 CurrentScore1 = 0;

	UPROPERTY(BlueprintReadWrite, Category = "Game")
	int32 CurrentScore2 = 0;

private:
	// List of active spectators watching the game
	TArray<FString> ActiveSpectators;

	// Current game state packet
	FGameStatePacket CurrentGameState;

	// Broadcast frequency (packets per second)
	float BroadcastRate = 30.f;
	float BroadcastTimer = 0.f;

	// Streaming settings
	bool bStreamingEnabled = false;
	FString StreamingServerAddress;
	FString StreamURL;

	// Stream ID for tracking this broadcast
	FString StreamID;

	/** Generate unique stream ID */
	void GenerateStreamID();

	/** Update game state from current actors */
	void UpdateGameState();

	/** Simulate sending data to spectators (in production, use real networking) */
	void SendStateToSpectators();
};
