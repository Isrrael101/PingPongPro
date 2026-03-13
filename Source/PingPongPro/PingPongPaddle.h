#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "PingPongPaddle.generated.h"

class UBoxComponent;
class UStaticMeshComponent;
class APingPongGameMode;
class APingPongBall;

UENUM(BlueprintType)
enum class EDifficulty : uint8
{
	Easy = 0,
	Medium = 1,
	Hard = 2,
	Extreme = 3
};

UCLASS()
class PINGPONGPRO_API APingPongPaddle : public APawn
{
	GENERATED_BODY()

public:
	APingPongPaddle();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UBoxComponent* PaddleBody;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* PaddleMesh;

	// Paddle handle
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* HandleMesh;

	UPROPERTY(BlueprintReadWrite, Category = "Game")
	APingPongGameMode* GameMode;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game")
	float PaddleSpeed = 3000.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game")
	float MaxReachY = 3000.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	EDifficulty Difficulty = EDifficulty::Extreme;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	float AIReactionTime = 0.1f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	float AIAccuracy = 0.9f;

	UFUNCTION(BlueprintCallable, Category = "Paddle")
	void SetIsPlayer2(bool bIsP2);

	UFUNCTION(BlueprintCallable, Category = "Paddle")
	float GetCurrentVelocity() const { return CurrentVelocity; }

private:
	bool bIsPlayer2 = false;
	float CurrentVelocity = 0.f;
	float AITargetY = 0.f;
	float AIReactionTimer = 0.f;

	void UpdateAIMovement(float DeltaTime);
	void ApplyPaddleMaterials();
};
