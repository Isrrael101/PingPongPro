#include "PingPongLevelManager.h"
#include "Engine/World.h"
#include "Engine/DirectionalLight.h"
#include "EngineUtils.h"
#include "Components/LightComponent.h"
#include "GameFramework/WorldSettings.h"

APingPongLevelManager::APingPongLevelManager()
{
	PrimaryActorTick.bCanEverTick = false;
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));
}

void APingPongLevelManager::BeginPlay()
{
	Super::BeginPlay();
	InitializeLevelSettings();
	LoadLevel(CurrentLevel);
}

void APingPongLevelManager::LoadLevel(EGameLevel Level)
{
	CurrentLevel = Level;
	FLevelSettings Settings = GetLevelSettings(Level);
	ApplyLevelSettings(Settings);
	UE_LOG(LogTemp, Warning, TEXT("Loaded level: %s"), *Settings.LevelName);
}

void APingPongLevelManager::InitializeLevelSettings()
{
	// Classic Arena - ITTF tournament standard
	FLevelSettings ClassicArena;
	ClassicArena.LevelName = TEXT("Classic Arena");
	ClassicArena.AmbientColor = FLinearColor(1.0f, 0.95f, 0.9f, 1.0f);  // Warm white
	ClassicArena.LightIntensity = 1.0f;
	ClassicArena.TableColor = FLinearColor(0.02f, 0.12f, 0.35f, 1.0f);   // ITTF blue
	ClassicArena.FloorColor = FLinearColor(0.08f, 0.06f, 0.12f, 1.0f);   // Dark
	ClassicArena.GravityScale = 1.0f;
	LevelSettingsMap.Add(EGameLevel::ClassicArena, ClassicArena);

	// Neon Court - Futuristic neon aesthetic
	FLevelSettings NeonCourt;
	NeonCourt.LevelName = TEXT("Neon Court");
	NeonCourt.AmbientColor = FLinearColor(0.3f, 0.0f, 0.8f, 1.0f);     // Purple neon
	NeonCourt.LightIntensity = 1.3f;
	NeonCourt.TableColor = FLinearColor(0.0f, 0.05f, 0.15f, 1.0f);     // Very dark blue
	NeonCourt.FloorColor = FLinearColor(0.02f, 0.02f, 0.05f, 1.0f);    // Almost black
	NeonCourt.GravityScale = 1.0f;
	LevelSettingsMap.Add(EGameLevel::NeonCourt, NeonCourt);

	// Outdoor Green - Natural setting
	FLevelSettings OutdoorGreen;
	OutdoorGreen.LevelName = TEXT("Outdoor Green");
	OutdoorGreen.AmbientColor = FLinearColor(0.9f, 1.0f, 0.85f, 1.0f);  // Natural daylight
	OutdoorGreen.LightIntensity = 1.5f;
	OutdoorGreen.TableColor = FLinearColor(0.0f, 0.25f, 0.1f, 1.0f);    // Forest green
	OutdoorGreen.FloorColor = FLinearColor(0.15f, 0.2f, 0.1f, 1.0f);    // Grass-like
	OutdoorGreen.GravityScale = 1.0f;
	LevelSettingsMap.Add(EGameLevel::OutdoorGreen, OutdoorGreen);

	// Space Station - Low gravity
	FLevelSettings SpaceStation;
	SpaceStation.LevelName = TEXT("Space Station");
	SpaceStation.AmbientColor = FLinearColor(0.3f, 0.4f, 0.6f, 1.0f);   // Cold blue
	SpaceStation.LightIntensity = 0.8f;
	SpaceStation.TableColor = FLinearColor(0.15f, 0.15f, 0.2f, 1.0f);   // Metallic grey
	SpaceStation.FloorColor = FLinearColor(0.1f, 0.1f, 0.12f, 1.0f);    // Metal floor
	SpaceStation.GravityScale = 0.3f;
	LevelSettingsMap.Add(EGameLevel::SpaceStation, SpaceStation);

	// CyberPunk - Dark neon city
	FLevelSettings CyberPunk;
	CyberPunk.LevelName = TEXT("CyberPunk");
	CyberPunk.AmbientColor = FLinearColor(0.8f, 0.1f, 0.3f, 1.0f);     // Hot pink
	CyberPunk.LightIntensity = 1.1f;
	CyberPunk.TableColor = FLinearColor(0.05f, 0.02f, 0.08f, 1.0f);    // Near black purple
	CyberPunk.FloorColor = FLinearColor(0.03f, 0.01f, 0.05f, 1.0f);    // Deep dark
	CyberPunk.GravityScale = 1.0f;
	LevelSettingsMap.Add(EGameLevel::CyberPunk, CyberPunk);
}

FLevelSettings APingPongLevelManager::GetLevelSettings(EGameLevel Level)
{
	if (LevelSettingsMap.Contains(Level))
	{
		return LevelSettingsMap[Level];
	}
	return LevelSettingsMap[EGameLevel::ClassicArena];
}

void APingPongLevelManager::ApplyLevelSettings(const FLevelSettings& Settings)
{
	AWorldSettings* WorldSettings = GetWorld()->GetWorldSettings();
	if (!WorldSettings) return;

	for (TActorIterator<ADirectionalLight> LightItr(GetWorld()); LightItr; ++LightItr)
	{
		LightItr->GetRootComponent()->SetVisibility(true);
		if (ULightComponent* LightComponent = LightItr->FindComponentByClass<ULightComponent>())
		{
			LightComponent->SetIntensity(Settings.LightIntensity * 1500.0f);
			LightComponent->SetLightColor(Settings.AmbientColor);
		}
	}

	UE_LOG(LogTemp, Warning, TEXT("Applied level settings: %s (Intensity: %.1f, Gravity: %.1f)"),
		*Settings.LevelName, Settings.LightIntensity, Settings.GravityScale);
}
