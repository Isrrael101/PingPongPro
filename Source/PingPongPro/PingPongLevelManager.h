#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PingPongLevelManager.generated.h"

UENUM(BlueprintType)
enum class EGameLevel : uint8
{
	ClassicArena = 0   UMETA(DisplayName = "Classic Arena"),
	NeonCourt = 1      UMETA(DisplayName = "Neon Court"),
	OutdoorGreen = 2   UMETA(DisplayName = "Outdoor Green"),
	SpaceStation = 3   UMETA(DisplayName = "Space Station"),
	CyberPunk = 4      UMETA(DisplayName = "CyberPunk")
};

USTRUCT(BlueprintType)
struct FLevelSettings
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, Category = "Level")
	FString LevelName;

	UPROPERTY(BlueprintReadWrite, Category = "Level")
	FLinearColor AmbientColor;

	UPROPERTY(BlueprintReadWrite, Category = "Level")
	float LightIntensity = 1.0f;

	UPROPERTY(BlueprintReadWrite, Category = "Level")
	FLinearColor TableColor;

	UPROPERTY(BlueprintReadWrite, Category = "Level")
	FLinearColor FloorColor;

	UPROPERTY(BlueprintReadWrite, Category = "Level")
	float GravityScale = 1.0f;
};

UCLASS()
class PINGPONGPRO_API APingPongLevelManager : public AActor
{
	GENERATED_BODY()

public:
	APingPongLevelManager();

	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable, Category = "Level")
	void LoadLevel(EGameLevel Level);

	UPROPERTY(BlueprintReadWrite, Category = "Level")
	EGameLevel CurrentLevel = EGameLevel::ClassicArena;

private:
	void InitializeLevelSettings();
	FLevelSettings GetLevelSettings(EGameLevel Level);
	void ApplyLevelSettings(const FLevelSettings& Settings);

	TMap<EGameLevel, FLevelSettings> LevelSettingsMap;
};
