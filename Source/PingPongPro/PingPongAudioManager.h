#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PingPongAudioManager.generated.h"

class UAudioComponent;
class USoundWaveProcedural;

UCLASS()
class PINGPONGPRO_API APingPongAudioManager : public AActor
{
	GENERATED_BODY()

public:
	APingPongAudioManager();

	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable, Category = "Audio")
	void PlayPaddleHitSound();

	UFUNCTION(BlueprintCallable, Category = "Audio")
	void PlayBallBounceSound();

	UFUNCTION(BlueprintCallable, Category = "Audio")
	void PlayScoreSound();

	UFUNCTION(BlueprintCallable, Category = "Audio")
	void PlayGameOverSound();

	UFUNCTION(BlueprintCallable, Category = "Audio")
	void PlayCrowdCheerSound();

	UFUNCTION(BlueprintCallable, Category = "Audio")
	void PlayWhistleSound();

	UFUNCTION(BlueprintCallable, Category = "Audio")
	void PlayRallyTensionSound();

	UFUNCTION(BlueprintCallable, Category = "Audio")
	void StartAmbientSound();

	UFUNCTION(BlueprintCallable, Category = "Audio")
	void StopAmbientSound();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
	float SoundVolume = 1.2f;

private:
	// Helper: play a PCM buffer as one-shot (creates fresh USoundWaveProcedural each call)
	void PlayPCMOnce(const TArray<uint8>& PCM, float Duration, float Volume, float Pitch) const;

	// Helper: convert float buffer to int16 PCM bytes
	TArray<uint8> FloatBufferToPCM(const TArray<float>& Buffer) const;
	// Reverb helper
	void AddReverb(TArray<float>& Buffer, int32 SampleRate, float DelayMs, float Decay) const;

	// Generate functions - each returns raw int16 PCM as bytes
	TArray<uint8> GenerateScoreJinglePCM();
	TArray<uint8> GenerateGameOverJinglePCM();
	TArray<uint8> GenerateCrowdCheerPCM();
	TArray<uint8> GenerateAmbientLoopPCM();
	TArray<uint8> GenerateWhistlePCM();
	TArray<uint8> GenerateRallyTensionPCM();
	TArray<uint8> GeneratePaddleHitPCM();
	TArray<uint8> GenerateBallBouncePCM();

	// Pre-generated PCM buffers
	TArray<uint8> ScorePCM;
	TArray<uint8> GameOverPCM;
	TArray<uint8> CrowdCheerPCM;
	TArray<uint8> AmbientPCM;
	TArray<uint8> WhistlePCM;
	TArray<uint8> RallyTensionPCM;
	TArray<uint8> PaddleHitPCM;
	TArray<uint8> BallBouncePCM;

	// Durations for each sound
	float ScoreDuration        = 0.9f;
	float GameOverDuration     = 1.8f;
	float CrowdCheerDuration   = 2.0f;
	float AmbientDuration      = 6.0f;
	float WhistleDuration      = 0.5f;
	float RallyTensionDuration = 2.0f;
	float PaddleHitDuration_AM = 0.2f;
	float BallBounceDuration   = 0.18f;

	// Ambient loop: uses USoundWaveProcedural with underflow re-queue
	UPROPERTY()
	USoundWaveProcedural* AmbientWave;

	UPROPERTY()
	UAudioComponent* AmbientAudioComponent;

	UFUNCTION()
	void OnAmbientUnderflow(USoundWaveProcedural* InWave, int32 SamplesNeeded);
};
