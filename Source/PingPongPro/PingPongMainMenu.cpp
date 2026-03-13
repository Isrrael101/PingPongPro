#include "PingPongMainMenu.h"
#include "Engine/Canvas.h"
#include "Kismet/GameplayStatics.h"

void APingPongMainMenu::BeginPlay()
{
	Super::BeginPlay();
	CurrentMenuState = EMenuState::MainMenu;
	SelectedMenuOption = 0;
	SelectedDifficulty = 1;
	SelectedLevel = 0;
	InputDebounceTimer = 0.f;
}

void APingPongMainMenu::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (InputDebounceTimer > 0.f)
	{
		InputDebounceTimer -= DeltaTime;
		return;
	}

	APlayerController* PC = GetOwningPlayerController();
	if (!PC) return;

	int32 Selection = -1;
	if      (PC->IsInputKeyDown(EKeys::One))   Selection = 0;
	else if (PC->IsInputKeyDown(EKeys::Two))   Selection = 1;
	else if (PC->IsInputKeyDown(EKeys::Three)) Selection = 2;
	else if (PC->IsInputKeyDown(EKeys::Four))  Selection = 3;

	if (Selection == -1) return;

	InputDebounceTimer = 0.3f;

	switch (CurrentMenuState)
	{
		case EMenuState::MainMenu:
			HandleMainMenuInput(Selection);
			break;
		case EMenuState::DifficultySelect:
			HandleDifficultyMenuInput(Selection);
			break;
		case EMenuState::LevelSelect:
			HandleLevelMenuInput(Selection);
			break;
		default:
			break;
	}
}

void APingPongMainMenu::DrawHUD()
{
	Super::DrawHUD();

	if (!Canvas) return;

	switch (CurrentMenuState)
	{
		case EMenuState::MainMenu:
			DrawMainMenu();
			break;
		case EMenuState::DifficultySelect:
			DrawDifficultyMenu();
			break;
		case EMenuState::LevelSelect:
			DrawLevelMenu();
			break;
		default:
			break;
	}
}

void APingPongMainMenu::DrawMainMenu()
{
	Canvas->DrawColor = MenuColor.ToFColor(true);
	Canvas->DrawText(GEngine->GetSmallFont(), TEXT("PING PONG PRO"), 100.f, 100.f, MenuScale, MenuScale);

	Canvas->DrawColor = FColor::White;
	Canvas->DrawText(GEngine->GetSmallFont(), TEXT("1. Start Game"), 100.f, 200.f, 1.5f, 1.5f);
	Canvas->DrawText(GEngine->GetSmallFont(), TEXT("2. Difficulty"), 100.f, 250.f, 1.5f, 1.5f);
	Canvas->DrawText(GEngine->GetSmallFont(), TEXT("3. Level"), 100.f, 300.f, 1.5f, 1.5f);
	Canvas->DrawText(GEngine->GetSmallFont(), TEXT("4. Quit"), 100.f, 350.f, 1.5f, 1.5f);
}

void APingPongMainMenu::DrawDifficultyMenu()
{
	Canvas->DrawColor = MenuColor.ToFColor(true);
	Canvas->DrawText(GEngine->GetSmallFont(), TEXT("SELECT DIFFICULTY"), 100.f, 100.f, MenuScale, MenuScale);

	Canvas->DrawColor = FColor::White;
	Canvas->DrawText(GEngine->GetSmallFont(), TEXT("Easy"), 100.f, 200.f, 1.5f, 1.5f);
	Canvas->DrawText(GEngine->GetSmallFont(), TEXT("Medium"), 100.f, 250.f, 1.5f, 1.5f);
	Canvas->DrawText(GEngine->GetSmallFont(), TEXT("Hard"), 100.f, 300.f, 1.5f, 1.5f);
	Canvas->DrawText(GEngine->GetSmallFont(), TEXT("Extreme"), 100.f, 350.f, 1.5f, 1.5f);
}

void APingPongMainMenu::DrawLevelMenu()
{
	Canvas->DrawColor = MenuColor.ToFColor(true);
	Canvas->DrawText(GEngine->GetSmallFont(), TEXT("SELECT LEVEL"), 100.f, 100.f, MenuScale, MenuScale);

	Canvas->DrawColor = FColor::White;
	Canvas->DrawText(GEngine->GetSmallFont(), TEXT("Classic Arena"), 100.f, 200.f, 1.5f, 1.5f);
	Canvas->DrawText(GEngine->GetSmallFont(), TEXT("Neon Court"), 100.f, 250.f, 1.5f, 1.5f);
	Canvas->DrawText(GEngine->GetSmallFont(), TEXT("Outdoor Green"), 100.f, 300.f, 1.5f, 1.5f);
}

void APingPongMainMenu::StartGame()
{
	CurrentMenuState = EMenuState::InGame;
	UE_LOG(LogTemp, Warning, TEXT("Game Started!"));
}

void APingPongMainMenu::SelectDifficulty(int32 DifficultyIndex)
{
	SelectedDifficulty = DifficultyIndex;
	UE_LOG(LogTemp, Warning, TEXT("Difficulty Selected: %d"), DifficultyIndex);
}

void APingPongMainMenu::SelectLevel(int32 LevelIndex)
{
	SelectedLevel = LevelIndex;
	UE_LOG(LogTemp, Warning, TEXT("Level Selected: %d"), LevelIndex);
}

void APingPongMainMenu::HandleMainMenuInput(int32 Selection)
{
	switch (Selection)
	{
		case 0:
			StartGame();
			break;
		case 1:
			CurrentMenuState = EMenuState::DifficultySelect;
			SelectedMenuOption = SelectedDifficulty;
			break;
		case 2:
			CurrentMenuState = EMenuState::LevelSelect;
			SelectedMenuOption = SelectedLevel;
			break;
		case 3:
			UE_LOG(LogTemp, Warning, TEXT("Game Quit"));
			GetWorld()->GetFirstPlayerController()->ConsoleCommand(TEXT("quit"));
			break;
	}
}

void APingPongMainMenu::HandleDifficultyMenuInput(int32 Selection)
{
	if (Selection < 4)
	{
		SelectDifficulty(Selection);
		CurrentMenuState = EMenuState::MainMenu;
		SelectedMenuOption = 0;
	}
}

void APingPongMainMenu::HandleLevelMenuInput(int32 Selection)
{
	if (Selection < 3)
	{
		SelectLevel(Selection);
		CurrentMenuState = EMenuState::MainMenu;
		SelectedMenuOption = 0;
	}
}
