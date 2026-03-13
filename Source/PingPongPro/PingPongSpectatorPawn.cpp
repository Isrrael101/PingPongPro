#include "PingPongSpectatorPawn.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"

APingPongSpectatorPawn::APingPongSpectatorPawn()
{
	PrimaryActorTick.bCanEverTick = true;

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Scene root for orbit pivot
	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	RootComponent = SceneRoot;

	// Camera boom - we rotate manually
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(SceneRoot);
	CameraBoom->TargetArmLength = 4500.f;
	CameraBoom->bUsePawnControlRotation = false;
	CameraBoom->bDoCollisionTest = false;
	CameraBoom->bEnableCameraLag = true;
	CameraBoom->CameraLagSpeed = 8.f;
	CameraBoom->SetRelativeRotation(FRotator(-35.f, 0.f, 0.f));

	// Camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;
}

void APingPongSpectatorPawn::BeginPlay()
{
	Super::BeginPlay();

	// Show mouse cursor
	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		PC->bShowMouseCursor = true;
		PC->bEnableClickEvents = true;
		PC->bEnableMouseOverEvents = true;
		// Don't capture mouse so cursor is always visible
		PC->SetInputMode(FInputModeGameAndUI().SetHideCursorDuringCapture(false));
	}

	// Find online manager
	TArray<AActor*> FoundActors;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), APingPongOnlineManager::StaticClass(), FoundActors);
	if (FoundActors.Num() > 0)
	{
		OnlineManager = Cast<APingPongOnlineManager>(FoundActors[0]);
	}

	OrbitPitch = -35.f;
	OrbitYaw = 0.f;
	SetActorLocation(FVector(0.f, 0.f, 800.f));

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 12.f, FColor::Cyan, TEXT("=== CAMERA CONTROLS ==="));
		GEngine->AddOnScreenDebugMessage(-1, 12.f, FColor::White, TEXT("Middle Mouse + Drag = Orbit / Rotate"));
		GEngine->AddOnScreenDebugMessage(-1, 12.f, FColor::White, TEXT("Right Mouse + Drag  = Pan"));
		GEngine->AddOnScreenDebugMessage(-1, 12.f, FColor::White, TEXT("Scroll Wheel        = Zoom In/Out"));
		GEngine->AddOnScreenDebugMessage(-1, 12.f, FColor::White, TEXT("WASD / Arrow Keys   = Move"));
		GEngine->AddOnScreenDebugMessage(-1, 12.f, FColor::White, TEXT("Q/E                 = Up/Down"));
		GEngine->AddOnScreenDebugMessage(-1, 12.f, FColor::White, TEXT("Home                = Reset Camera"));
	}
}

void APingPongSpectatorPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	ProcessCameraInput(DeltaTime);

	if (bConnectedToStream && !bStreamPaused)
	{
		UpdateCameraView();
	}
}

// ============================================================
// RAW INPUT POLLING  (bypasses Enhanced Input entirely)
// Works with middle mouse, right mouse, scroll, WASD
// ============================================================

void APingPongSpectatorPawn::ProcessCameraInput(float DeltaTime)
{
	APlayerController* PC = Cast<APlayerController>(GetController());
	if (!PC) return;

	// Get current mouse position
	float MouseX = 0.f, MouseY = 0.f;
	PC->GetMousePosition(MouseX, MouseY);

	// Calculate mouse delta
	float DeltaMouseX = 0.f;
	float DeltaMouseY = 0.f;

	if (bHasPrevMouse)
	{
		DeltaMouseX = MouseX - PrevMouseX;
		DeltaMouseY = MouseY - PrevMouseY;
	}

	PrevMouseX = MouseX;
	PrevMouseY = MouseY;
	bHasPrevMouse = true;

	// === MIDDLE MOUSE: Orbit rotation ===
	if (PC->IsInputKeyDown(EKeys::MiddleMouseButton))
	{
		OrbitYaw += DeltaMouseX * CameraRotateSpeed * 0.15f;
		OrbitPitch = FMath::Clamp(OrbitPitch - DeltaMouseY * CameraRotateSpeed * 0.15f, -89.f, 15.f);
		CameraBoom->SetRelativeRotation(FRotator(OrbitPitch, OrbitYaw, 0.f));
	}

	// === RIGHT MOUSE: Pan (drag to move) ===
	if (PC->IsInputKeyDown(EKeys::RightMouseButton))
	{
		FVector Right = CameraBoom->GetRightVector();
		FVector Forward = CameraBoom->GetForwardVector();
		Forward.Z = 0.f;
		Forward.Normalize();

		FVector PanOffset = (Right * -DeltaMouseX + Forward * DeltaMouseY) * CameraPanSpeed * 0.02f * DeltaTime;
		AddActorWorldOffset(PanOffset);
	}

	// === MOUSE WHEEL: Zoom ===
	if (PC->WasInputKeyJustPressed(EKeys::MouseScrollUp))
	{
		ZoomCamera(-1.f);
	}
	if (PC->WasInputKeyJustPressed(EKeys::MouseScrollDown))
	{
		ZoomCamera(1.f);
	}

	// === WASD / Arrow Keys: Pan movement ===
	float ForwardInput = 0.f;
	float RightInput = 0.f;
	float UpInput = 0.f;

	if (PC->IsInputKeyDown(EKeys::W) || PC->IsInputKeyDown(EKeys::Up))    ForwardInput += 1.f;
	if (PC->IsInputKeyDown(EKeys::S) || PC->IsInputKeyDown(EKeys::Down))  ForwardInput -= 1.f;
	if (PC->IsInputKeyDown(EKeys::D) || PC->IsInputKeyDown(EKeys::Right)) RightInput += 1.f;
	if (PC->IsInputKeyDown(EKeys::A) || PC->IsInputKeyDown(EKeys::Left))  RightInput -= 1.f;
	if (PC->IsInputKeyDown(EKeys::E) || PC->IsInputKeyDown(EKeys::SpaceBar)) UpInput += 1.f;
	if (PC->IsInputKeyDown(EKeys::Q) || PC->IsInputKeyDown(EKeys::LeftControl)) UpInput -= 1.f;

	if (!FMath::IsNearlyZero(ForwardInput) || !FMath::IsNearlyZero(RightInput) || !FMath::IsNearlyZero(UpInput))
	{
		FVector CamForward = CameraBoom->GetForwardVector();
		CamForward.Z = 0.f;
		CamForward.Normalize();
		FVector CamRight = CameraBoom->GetRightVector();

		FVector Movement = (CamForward * ForwardInput + CamRight * RightInput + FVector::UpVector * UpInput);
		Movement = Movement.GetClampedToMaxSize(1.f) * CameraPanSpeed * DeltaTime;
		AddActorWorldOffset(Movement);
	}

	// === HOME: Reset camera ===
	if (PC->WasInputKeyJustPressed(EKeys::Home))
	{
		ResetCameraView();
	}
}

// ============================================================
// CAMERA
// ============================================================

void APingPongSpectatorPawn::ZoomCamera(float Delta)
{
	if (CameraBoom)
	{
		float NewArmLength = FMath::Clamp(
			CameraBoom->TargetArmLength + Delta * CameraZoomSpeed,
			300.f,
			15000.f
		);
		CameraBoom->TargetArmLength = NewArmLength;
	}
}

void APingPongSpectatorPawn::ResetCameraView()
{
	OrbitYaw = 0.f;
	OrbitPitch = -35.f;

	if (CameraBoom)
	{
		CameraBoom->TargetArmLength = 4500.f;
		CameraBoom->SetRelativeRotation(FRotator(OrbitPitch, OrbitYaw, 0.f));
	}

	SetActorLocation(FVector(0.f, 0.f, 800.f));

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Cyan, TEXT("Camera Reset!"));
	}
}

// ============================================================
// SPECTATOR / STREAM
// ============================================================

void APingPongSpectatorPawn::ConnectToStream(const FString& StreamID)
{
	if (bConnectedToStream)
	{
		DisconnectFromStream();
	}

	bConnectedToStream = true;
	ConnectedStreamID = StreamID;

	if (OnlineManager)
	{
		OnlineManager->AddSpectator(SpectatorName);
	}
}

void APingPongSpectatorPawn::DisconnectFromStream()
{
	if (!bConnectedToStream) return;

	bConnectedToStream = false;
	if (OnlineManager)
	{
		OnlineManager->RemoveSpectator(SpectatorName);
	}
	ConnectedStreamID = TEXT("");
}

void APingPongSpectatorPawn::SetShowHUD(bool bShow)
{
	bShowHUD = bShow;
}

void APingPongSpectatorPawn::TogglePauseStream()
{
	bStreamPaused = !bStreamPaused;
}

void APingPongSpectatorPawn::OnReceiveGameState(const FGameStatePacket& GameState)
{
	if (!bConnectedToStream) return;
	LastReceivedGameState = GameState;
}

void APingPongSpectatorPawn::UpdateCameraView()
{
	if (LastReceivedGameState.BallLocation != FVector::ZeroVector)
	{
		FVector TargetLocation = LastReceivedGameState.BallLocation + FVector(0.f, 0.f, 300.f);
		SetActorLocation(FMath::VInterpTo(GetActorLocation(), TargetLocation, GetWorld()->DeltaTimeSeconds, 2.f));
	}
}
