#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "PingPongHUD.generated.h"

class APingPongGameMode;

UCLASS()
class PINGPONGPRO_API APingPongHUD : public AHUD
{
	GENERATED_BODY()

public:
	virtual void BeginPlay() override;
	virtual void DrawHUD() override;

	UPROPERTY(BlueprintReadWrite, Category = "HUD")
	FLinearColor ScoreColor = FLinearColor::Yellow;

	UPROPERTY(BlueprintReadWrite, Category = "HUD")
	FLinearColor TextColor = FLinearColor::White;

	UPROPERTY(BlueprintReadWrite, Category = "HUD")
	float FontScale = 2.0f;

private:
	APingPongGameMode* GameMode;

	void DrawScore();
	void DrawGameInfo();
};
