#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PingPongOnlineManager.h"
#include "SpectatorExample.generated.h"

/**
 * Example - How to use the Spectator System
 *
 * This class demonstrates:
 * 1. Creating a game stream
 * 2. Sending spectators to watch
 * 3. Handling spectator events
 * 4. Broadcasting game state
 */
UCLASS()
class PINGPONGPRO_API ASpectatorExample : public AActor
{
	GENERATED_BODY()

public:
	ASpectatorExample();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	// === EXAMPLE USAGE ===

	/** Example 1: Start a game broadcast */
	UFUNCTION(BlueprintCallable, Category = "Example")
	void StartGameBroadcast();

	/** Example 2: Add spectators to the stream */
	UFUNCTION(BlueprintCallable, Category = "Example")
	void AddTestSpectators();

	/** Example 3: Broadcast game state periodically */
	UFUNCTION(BlueprintCallable, Category = "Example")
	void SimulateGameplay();

	/** Example 4: Log spectator information */
	UFUNCTION(BlueprintCallable, Category = "Example")
	void LogSpectatorInfo();

	/** Example 5: Stop broadcast */
	UFUNCTION(BlueprintCallable, Category = "Example")
	void StopBroadcast();

private:
	APingPongOnlineManager* OnlineManager = nullptr;
	float GameTimer = 0.f;
	int32 RallyCount = 0;

	/** Callback for game state updates */
	UFUNCTION()
	void OnGameStateUpdated(const FGameStatePacket& GameState);

	/** Callback for spectator joined */
	UFUNCTION()
	void OnSpectatorJoined(const FString& SpectatorName, int32 Count);
};
