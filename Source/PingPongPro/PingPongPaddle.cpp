#include "PingPongPaddle.h"
#include "PingPongBall.h"
#include "PingPongGameMode.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "Materials/MaterialInstanceDynamic.h"

APingPongPaddle::APingPongPaddle()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.TickInterval = 0.008f;  // 120fps tick for smooth precise movement

	PaddleBody = CreateDefaultSubobject<UBoxComponent>(TEXT("PaddleBody"));
	RootComponent = PaddleBody;
	PaddleBody->SetBoxExtent(FVector(25.f, 100.f, 150.f));
	PaddleBody->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	PaddleBody->SetCollisionProfileName(TEXT("BlockAllDynamic"));

	// Paddle face (flat rectangular shape like a real paddle)
	PaddleMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PaddleMesh"));
	PaddleMesh->SetupAttachment(PaddleBody);
	PaddleMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	PaddleMesh->SetRelativeScale3D(FVector(0.5f, 2.0f, 3.0f));

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeMesh.Succeeded())
	{
		PaddleMesh->SetStaticMesh(CubeMesh.Object);
	}

	// Handle (cylinder below the paddle face)
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderMesh(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	HandleMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("HandleMesh"));
	HandleMesh->SetupAttachment(PaddleBody);
	HandleMesh->SetRelativeLocation(FVector(0.f, 0.f, -200.f));
	HandleMesh->SetRelativeScale3D(FVector(0.12f, 0.12f, 1.5f));
	HandleMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CylinderMesh.Succeeded())
	{
		HandleMesh->SetStaticMesh(CylinderMesh.Object);
	}
}

void APingPongPaddle::BeginPlay()
{
	Super::BeginPlay();
	AITargetY = GetActorLocation().Y;

	// Apply difficulty settings - professional level
	switch (Difficulty)
	{
		case EDifficulty::Easy:
			PaddleSpeed = 1500.f;
			AIReactionTime = 0.4f;
			AIAccuracy = 0.6f;
			break;
		case EDifficulty::Medium:
			PaddleSpeed = 2500.f;
			AIReactionTime = 0.2f;
			AIAccuracy = 0.8f;
			break;
		case EDifficulty::Hard:
			PaddleSpeed = 3500.f;
			AIReactionTime = 0.08f;
			AIAccuracy = 0.93f;
			break;
		case EDifficulty::Extreme:
			// Professional level: instant reaction, nearly perfect accuracy
			PaddleSpeed = 6000.f;
			AIReactionTime = 0.005f;
			AIAccuracy = 0.995f;
			break;
	}

	AIReactionTimer = AIReactionTime;

	// Apply colored materials
	ApplyPaddleMaterials();

	UE_LOG(LogTemp, Warning, TEXT("Paddle initialized: Speed=%.0f, Reaction=%.3f, Accuracy=%.2f"),
		PaddleSpeed, AIReactionTime, AIAccuracy);
}

void APingPongPaddle::ApplyPaddleMaterials()
{
	// Real paddle colors: Player 1 = Red side, Player 2 = Black side
	FLinearColor PaddleColor = bIsPlayer2
		? FLinearColor(0.05f, 0.05f, 0.05f, 1.0f)   // Black rubber
		: FLinearColor(0.8f, 0.05f, 0.05f, 1.0f);    // Red rubber

	if (PaddleMesh)
	{
		UMaterialInterface* BaseMat = PaddleMesh->GetMaterial(0);
		if (BaseMat)
		{
			UMaterialInstanceDynamic* PaddleMat = UMaterialInstanceDynamic::Create(BaseMat, this);
			PaddleMat->SetVectorParameterValue(TEXT("BaseColor"), PaddleColor);
			PaddleMat->SetScalarParameterValue(TEXT("Roughness"), 0.7f); // Rubber-like
			PaddleMesh->SetMaterial(0, PaddleMat);
		}
	}

	// Handle - wood brown
	if (HandleMesh)
	{
		UMaterialInterface* BaseMat = HandleMesh->GetMaterial(0);
		if (BaseMat)
		{
			UMaterialInstanceDynamic* HandleMat = UMaterialInstanceDynamic::Create(BaseMat, this);
			HandleMat->SetVectorParameterValue(TEXT("BaseColor"), FLinearColor(0.4f, 0.25f, 0.1f, 1.0f));
			HandleMat->SetScalarParameterValue(TEXT("Roughness"), 0.6f);
			HandleMesh->SetMaterial(0, HandleMat);
		}
	}
}

void APingPongPaddle::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	UpdateAIMovement(DeltaTime);
}

void APingPongPaddle::SetIsPlayer2(bool bIsP2)
{
	bIsPlayer2 = bIsP2;
}

void APingPongPaddle::UpdateAIMovement(float DeltaTime)
{
	if (!GameMode || !GameMode->Ball) return;

	AIReactionTimer -= DeltaTime;
	if (AIReactionTimer <= 0.f)
	{
		AIReactionTimer = AIReactionTime;

		FVector BallLoc = GameMode->Ball->GetActorLocation();
		FVector BallVel = GameMode->Ball->ProjectileMovement ? GameMode->Ball->ProjectileMovement->Velocity : FVector::ZeroVector;

		float PredictedY = BallLoc.Y;
		if (BallVel.Size2D() > 0.f)
		{
			// Professional AI: predict where ball will arrive at paddle's X position
			float DeltaX = GetActorLocation().X - BallLoc.X;

			// Only predict when ball is coming toward this paddle
			bool bBallComingToward = (bIsPlayer2 && BallVel.X > 0.f) || (!bIsPlayer2 && BallVel.X < 0.f);

			if (bBallComingToward && FMath::Abs(BallVel.X) > 1.f)
			{
				float TimeToReach = FMath::Abs(DeltaX / BallVel.X);
				PredictedY = BallLoc.Y + (BallVel.Y * TimeToReach);

				// Clamp to arena bounds with wall-bounce prediction
				float BoundsY = MaxReachY;
				while (PredictedY > BoundsY || PredictedY < -BoundsY)
				{
					if (PredictedY > BoundsY)
						PredictedY = 2.f * BoundsY - PredictedY;
					else if (PredictedY < -BoundsY)
						PredictedY = -2.f * BoundsY - PredictedY;
				}
			}
			else
			{
				// Ball going away, return to center
				PredictedY = 0.f;
			}
		}

		if (FMath::RandRange(0.f, 1.f) < AIAccuracy)
		{
			AITargetY = FMath::Clamp(PredictedY, -MaxReachY, MaxReachY);
		}
		else
		{
			float ErrorRange = (Difficulty == EDifficulty::Extreme) ? 100.f : 500.f;
			AITargetY = FMath::Clamp(PredictedY + FMath::RandRange(-ErrorRange, ErrorRange), -MaxReachY, MaxReachY);
		}
	}

	FVector CurrentLoc = GetActorLocation();
	float DeltaY = AITargetY - CurrentLoc.Y;
	float Direction = FMath::Sign(DeltaY);
	float MoveDistance = FMath::Min(FMath::Abs(DeltaY), PaddleSpeed * DeltaTime);

	SetActorLocation(FVector(CurrentLoc.X, CurrentLoc.Y + Direction * MoveDistance, CurrentLoc.Z));
	CurrentVelocity = Direction * MoveDistance / DeltaTime;
}
