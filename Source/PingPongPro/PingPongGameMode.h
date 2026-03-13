#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "PingPongGameMode.generated.h"

class APingPongBall;
class APingPongPaddle;
class APingPongObsidianLogger;
class APingPongAudioManager;

UCLASS()
class PINGPONGPRO_API APingPongGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	APingPongGameMode();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(BlueprintReadWrite)
	int32 Score1 = 0;

	UPROPERTY(BlueprintReadWrite)
	int32 Score2 = 0;

	UPROPERTY(BlueprintReadWrite, Category = "Game")
	APingPongBall* Ball = nullptr;

	UPROPERTY(BlueprintReadWrite, Category = "Game")
	APingPongPaddle* Paddle1 = nullptr;

	UPROPERTY(BlueprintReadWrite, Category = "Game")
	APingPongPaddle* Paddle2 = nullptr;

	UPROPERTY(BlueprintReadWrite, Category = "Game")
	APingPongObsidianLogger* Logger = nullptr;

	UPROPERTY(BlueprintReadWrite, Category = "Audio")
	APingPongAudioManager* AudioManager = nullptr;

private:
	void CheckScore();
	void CheckRally();
	void DrawDebugGame();

	int32 LastRallyCount = 0;
	bool bRallyTensionPlayed = false;
};
