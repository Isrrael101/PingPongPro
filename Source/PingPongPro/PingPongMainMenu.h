#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "PingPongMainMenu.generated.h"

UENUM(BlueprintType)
enum class EMenuState : uint8
{
	MainMenu = 0,
	DifficultySelect = 1,
	LevelSelect = 2,
	InGame = 3
};

UCLASS()
class PINGPONGPRO_API APingPongMainMenu : public AHUD
{
	GENERATED_BODY()

public:
	virtual void BeginPlay() override;
	virtual void DrawHUD() override;
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(BlueprintReadWrite, Category = "Menu")
	EMenuState CurrentMenuState = EMenuState::MainMenu;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Menu")
	FLinearColor MenuColor = FLinearColor::Blue;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Menu")
	float MenuScale = 2.0f;

	UFUNCTION(BlueprintCallable, Category = "Menu")
	void StartGame();

	UFUNCTION(BlueprintCallable, Category = "Menu")
	void SelectDifficulty(int32 DifficultyIndex);

	UFUNCTION(BlueprintCallable, Category = "Menu")
	void SelectLevel(int32 LevelIndex);

private:
	int32 SelectedMenuOption = 0;
	int32 SelectedDifficulty = 1;
	int32 SelectedLevel = 0;
	float InputDebounceTimer = 0.f;

	void DrawMainMenu();
	void DrawDifficultyMenu();
	void DrawLevelMenu();

	void HandleMainMenuInput(int32 Selection);
	void HandleDifficultyMenuInput(int32 Selection);
	void HandleLevelMenuInput(int32 Selection);
};
