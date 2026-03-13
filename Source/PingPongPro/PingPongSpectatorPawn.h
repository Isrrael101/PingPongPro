#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "PingPongOnlineManager.h"
#include "PingPongSpectatorPawn.generated.h"

class USpringArmComponent;
class UCameraComponent;

/**
 * Spectator pawn - orbit camera with middle-mouse rotation, scroll zoom, WASD pan
 * Uses raw input polling in Tick (compatible with Enhanced Input / UE5.7)
 */
UCLASS()
class PINGPONGPRO_API APingPongSpectatorPawn : public APawn
{
	GENERATED_BODY()

public:
	APingPongSpectatorPawn();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	// === SPECTATOR CONTROLS ===

	UFUNCTION(BlueprintCallable, Category = "Spectator|Stream")
	void ConnectToStream(const FString& StreamID);

	UFUNCTION(BlueprintCallable, Category = "Spectator|Stream")
	void DisconnectFromStream();

	UFUNCTION(BlueprintCallable, Category = "Spectator|Info")
	bool IsWatchingStream() const { return bConnectedToStream; }

	UFUNCTION(BlueprintCallable, Category = "Spectator|Info")
	FString GetSpectatorName() const { return SpectatorName; }

	UFUNCTION(BlueprintCallable, Category = "Spectator|Config")
	void SetSpectatorName(const FString& NewName) { SpectatorName = NewName; }

	UFUNCTION(BlueprintCallable, Category = "Spectator|Camera")
	void ZoomCamera(float Delta);

	UFUNCTION(BlueprintCallable, Category = "Spectator|Camera")
	void ResetCameraView();

	UFUNCTION(BlueprintCallable, Category = "Spectator|Display")
	FGameStatePacket GetCurrentGameState() const { return LastReceivedGameState; }

	UFUNCTION(BlueprintCallable, Category = "Spectator|Display")
	void SetShowHUD(bool bShow);

	UFUNCTION(BlueprintCallable, Category = "Spectator|Playback")
	void TogglePauseStream();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	USceneComponent* SceneRoot = nullptr;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	USpringArmComponent* CameraBoom = nullptr;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	UCameraComponent* FollowCamera = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spectator|Camera")
	float CameraZoomSpeed = 300.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spectator|Camera")
	float CameraRotateSpeed = 3.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spectator|Camera")
	float CameraPanSpeed = 3000.f;

	UPROPERTY(BlueprintReadWrite, Category = "Spectator|Config")
	FString SpectatorName = TEXT("Spectator");

	bool bConnectedToStream = false;
	FString ConnectedStreamID;
	FGameStatePacket LastReceivedGameState;
	bool bShowHUD = true;
	bool bStreamPaused = false;

	APingPongOnlineManager* OnlineManager = nullptr;

	UFUNCTION()
	void OnReceiveGameState(const FGameStatePacket& GameState);

	void UpdateCameraView();

private:
	float OrbitYaw = 0.f;
	float OrbitPitch = -35.f;

	float PrevMouseX = 0.f;
	float PrevMouseY = 0.f;
	bool bHasPrevMouse = false;

	void ProcessCameraInput(float DeltaTime);
};
