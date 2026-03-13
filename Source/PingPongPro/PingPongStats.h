#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "PingPongStats.generated.h"

USTRUCT(BlueprintType)
struct FPlayerStats
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, Category = "Stats")
	int32 Score = 0;

	UPROPERTY(BlueprintReadWrite, Category = "Stats")
	int32 HitsCount = 0;

	UPROPERTY(BlueprintReadWrite, Category = "Stats")
	float AccuracyPercent = 0.0f;

	UPROPERTY(BlueprintReadWrite, Category = "Stats")
	float GameTime = 0.0f;
};

UCLASS(BlueprintType)
class PINGPONGPRO_API UPingPongStats : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite, Category = "Stats")
	FPlayerStats Player1Stats;

	UPROPERTY(BlueprintReadWrite, Category = "Stats")
	FPlayerStats Player2Stats;

	UFUNCTION(BlueprintCallable, Category = "Stats")
	void RecordHit(int32 PlayerIndex);

	UFUNCTION(BlueprintCallable, Category = "Stats")
	void ResetStats();

	UFUNCTION(BlueprintCallable, Category = "Stats")
	FString GetStatsAsString();
};
