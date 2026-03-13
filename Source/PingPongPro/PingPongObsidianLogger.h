#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PingPongObsidianLogger.generated.h"

UCLASS()
class PINGPONGPRO_API APingPongObsidianLogger : public AActor
{
	GENERATED_BODY()

public:
	APingPongObsidianLogger();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UFUNCTION(BlueprintCallable, Category = "Obsidian")
	void StartGameLog();

	UFUNCTION(BlueprintCallable, Category = "Obsidian")
	void EndGameLog();

	UFUNCTION(BlueprintCallable, Category = "Obsidian")
	void LogGameState(int32 Score1, int32 Score2);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Obsidian")
	bool bEnableLogging = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Obsidian")
	FString LogPath = TEXT("C:/Users/isrra/Desktop/simul/PingPong_Games/");

private:
	FString CurrentGameLogFile;
	FDateTime GameStartTime;
	FString GameLogContent;
};
