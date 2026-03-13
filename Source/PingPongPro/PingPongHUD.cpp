#include "PingPongHUD.h"
#include "PingPongGameMode.h"
#include "Engine/Canvas.h"

void APingPongHUD::BeginPlay()
{
	Super::BeginPlay();
	GameMode = Cast<APingPongGameMode>(GetWorld()->GetAuthGameMode());
}

void APingPongHUD::DrawHUD()
{
	Super::DrawHUD();

	if (!Canvas || !GameMode) return;

	DrawScore();
	DrawGameInfo();
}

void APingPongHUD::DrawScore()
{
	if (!Canvas) return;

	FVector2D ScreenSize = FVector2D(Canvas->SizeX, Canvas->SizeY);
	FString ScoreText = FString::Printf(TEXT("AI 1: %d  |  AI 2: %d"),
		GameMode->Score1, GameMode->Score2);

	Canvas->DrawColor = ScoreColor.ToFColor(true);
	Canvas->DrawText(GEngine->GetSmallFont(), ScoreText, ScreenSize.X / 2 - 150.f, 50.f, FontScale, FontScale);
}

void APingPongHUD::DrawGameInfo()
{
	if (!Canvas) return;

	FVector2D ScreenSize = FVector2D(Canvas->SizeX, Canvas->SizeY);
	FString InfoText = TEXT("Ping Pong Pro - AI vs AI");

	Canvas->DrawColor = TextColor.ToFColor(true);
	Canvas->DrawText(GEngine->GetSmallFont(), InfoText, 20.f, ScreenSize.Y - 40.f, 1.5f, 1.5f);
}
