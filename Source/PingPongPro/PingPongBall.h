#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PingPongBall.generated.h"

class USphereComponent;
class UProjectileMovementComponent;
class UStaticMeshComponent;
class APingPongPaddle;

UCLASS()
class PINGPONGPRO_API APingPongBall : public AActor
{
	GENERATED_BODY()

public:
	APingPongBall();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USphereComponent* CollisionSphere;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* BallMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UProjectileMovementComponent* ProjectileMovement;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ball")
	float InitialSpeed = 1200.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ball")
	float MaxSpeed = 3500.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ball")
	float SpeedIncrement = 50.f;

	// Rally counter for tension sounds
	UPROPERTY(BlueprintReadOnly, Category = "Ball")
	int32 RallyCount = 0;

	UFUNCTION(BlueprintCallable, Category = "Ball")
	void ResetBall();

	UFUNCTION(BlueprintCallable, Category = "Ball")
	void OnHitByPaddle(APingPongPaddle* Paddle);

	UFUNCTION()
	void OnBounce(const FHitResult& ImpactResult, const FVector& ImpactVelocity);

private:
	void UpdateBallPhysics();

	// Procedural PCM generation (UE5.7 compatible via USoundWaveProcedural)
	TArray<uint8> GenerateTableBouncePCM();
	TArray<uint8> GeneratePaddleHitPCM();
	TArray<uint8> GenerateWallBouncePCM();
	TArray<uint8> GenerateNetHitPCM();
	TArray<uint8> GenerateSwooshPCM();

	// Helper: convert float buffer to int16 PCM bytes
	TArray<uint8> FloatBufferToPCM(const TArray<float>& Buffer);

	// Helper: play a PCM buffer as a one-shot sound (creates USoundWaveProcedural)
	void PlayPCMOnce(const TArray<uint8>& PCM, float Duration, float Volume, float Pitch) const;

	// Helper for PCM generation
	void AddSineWave(TArray<float>& Buffer, int32 SampleRate, float Frequency, float Amplitude, float StartTime, float Duration, float DecayRate);
	void AddNoiseBurst(TArray<float>& Buffer, int32 SampleRate, float Amplitude, float StartTime, float Duration, float DecayRate);
	void AddClickTransient(TArray<float>& Buffer, int32 SampleRate, float Amplitude, float Duration);
	void AddReverb(TArray<float>& Buffer, int32 SampleRate, float DelayMs, float Decay);

	// Pre-generated PCM buffers (int16 stereo data stored as bytes)
	TArray<uint8> TableBouncePCM;
	TArray<uint8> PaddleHitPCM;
	TArray<uint8> WallBouncePCM;
	TArray<uint8> NetHitPCM;
	TArray<uint8> SwooshPCM;

	// Durations matching each sound
	float TableBounceDuration = 0.18f;
	float PaddleHitDuration   = 0.20f;
	float WallBounceDuration  = 0.20f;
	float NetHitDuration      = 0.35f;
	float SwooshDuration      = 0.15f;

	float SwooshCooldown = 0.f;
};
