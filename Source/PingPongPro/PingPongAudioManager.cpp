#include "PingPongAudioManager.h"
#include "Sound/SoundWaveProcedural.h"
#include "Kismet/GameplayStatics.h"
#include "Components/AudioComponent.h"

static const int32 kAMSampleRate = 44100;

APingPongAudioManager::APingPongAudioManager()
{
	PrimaryActorTick.bCanEverTick = false;
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));
	AmbientWave = nullptr;
	AmbientAudioComponent = nullptr;
}

void APingPongAudioManager::BeginPlay()
{
	Super::BeginPlay();

	// Pre-generate all PCM buffers at startup
	ScorePCM         = GenerateScoreJinglePCM();
	GameOverPCM      = GenerateGameOverJinglePCM();
	CrowdCheerPCM    = GenerateCrowdCheerPCM();
	AmbientPCM       = GenerateAmbientLoopPCM();
	WhistlePCM       = GenerateWhistlePCM();
	RallyTensionPCM  = GenerateRallyTensionPCM();
	PaddleHitPCM     = GeneratePaddleHitPCM();
	BallBouncePCM    = GenerateBallBouncePCM();

	// Start ambient crowd murmur
	StartAmbientSound();
}

// ============================================================
// PCM HELPERS
// ============================================================

TArray<uint8> APingPongAudioManager::FloatBufferToPCM(const TArray<float>& Buffer) const
{
	TArray<uint8> PCM;
	PCM.SetNumUninitialized(Buffer.Num() * sizeof(int16));
	int16* Samples = reinterpret_cast<int16*>(PCM.GetData());
	for (int32 i = 0; i < Buffer.Num(); i++)
	{
		Samples[i] = static_cast<int16>(FMath::Clamp(Buffer[i] * 32767.f, -32767.f, 32767.f));
	}
	return PCM;
}

void APingPongAudioManager::PlayPCMOnce(const TArray<uint8>& PCM, float Duration, float Volume, float Pitch) const
{
	if (PCM.Num() == 0) return;

	USoundWaveProcedural* Wave = NewObject<USoundWaveProcedural>(GetTransientPackage());
	Wave->SetSampleRate(kAMSampleRate);
	Wave->NumChannels = 1;
	Wave->Duration = Duration;
	Wave->SoundGroup = SOUNDGROUP_Effects;
	Wave->bLooping = false;
	Wave->QueueAudio(PCM.GetData(), PCM.Num());

	UGameplayStatics::PlaySound2D(const_cast<APingPongAudioManager*>(this), Wave, Volume, Pitch);
}

void APingPongAudioManager::AddReverb(TArray<float>& Buffer, int32 SampleRate, float DelayMs, float Decay) const
{
	int32 DelaySamples = FMath::RoundToInt(SampleRate * DelayMs / 1000.f);
	if (DelaySamples <= 0 || DelaySamples >= Buffer.Num()) return;
	for (int32 i = DelaySamples; i < Buffer.Num(); i++)
	{
		Buffer[i] += Buffer[i - DelaySamples] * Decay;
	}
}

// ============================================================
// SOUND GENERATORS
// ============================================================

TArray<uint8> APingPongAudioManager::GenerateScoreJinglePCM()
{
	int32 NumSamples = FMath::RoundToInt(kAMSampleRate * ScoreDuration);
	TArray<float> Buffer;
	Buffer.SetNumZeroed(NumSamples);

	struct NoteData { float Freq; float Start; float Dur; float Amp; };
	TArray<NoteData> Notes = {
		{523.f, 0.0f, 0.2f, 0.65f},
		{659.f, 0.12f, 0.2f, 0.65f},
		{784.f, 0.24f, 0.25f, 0.7f},
		{1047.f, 0.4f, 0.5f, 0.8f}
	};

	for (const auto& Note : Notes)
	{
		int32 StartSample = FMath::RoundToInt(Note.Start * kAMSampleRate);
		int32 NoteSamples = FMath::RoundToInt(Note.Dur * kAMSampleRate);
		for (int32 i = 0; i < NoteSamples && (StartSample + i) < NumSamples; i++)
		{
			float t = (float)i / (float)kAMSampleRate;
			float Envelope = FMath::Exp(-t * 6.f);
			float Sample = FMath::Sin(2.f * PI * Note.Freq * t) * 0.5f;
			Sample += FMath::Sin(2.f * PI * Note.Freq * 2.f * t) * 0.25f * FMath::Exp(-t * 10.f);
			Sample += FMath::Sin(2.f * PI * Note.Freq * 3.f * t) * 0.12f * FMath::Exp(-t * 15.f);
			Sample += FMath::Sin(2.f * PI * Note.Freq * 4.f * t) * 0.06f * FMath::Exp(-t * 20.f);
			Sample += FMath::Sin(2.f * PI * Note.Freq * 5.f * t) * 0.03f * FMath::Exp(-t * 25.f);
			if (Note.Start > 0.3f)
			{
				float Vibrato = FMath::Sin(2.f * PI * 5.5f * t) * 0.02f;
				Sample *= (1.f + Vibrato);
			}
			Buffer[StartSample + i] += Sample * Note.Amp * Envelope;
		}
	}

	AddReverb(Buffer, kAMSampleRate, 45.f, 0.25f);
	AddReverb(Buffer, kAMSampleRate, 90.f, 0.12f);
	return FloatBufferToPCM(Buffer);
}

TArray<uint8> APingPongAudioManager::GenerateGameOverJinglePCM()
{
	int32 NumSamples = FMath::RoundToInt(kAMSampleRate * GameOverDuration);
	TArray<float> Buffer;
	Buffer.SetNumZeroed(NumSamples);

	struct NoteData { float Freq; float Start; float Dur; float Amp; };
	TArray<NoteData> Notes = {
		{784.f, 0.0f, 0.22f, 0.8f},
		{659.f, 0.18f, 0.22f, 0.8f},
		{523.f, 0.36f, 0.22f, 0.8f},
		{392.f, 0.55f, 0.35f, 0.85f},
		{262.f, 0.85f, 0.95f, 0.9f}
	};

	for (const auto& Note : Notes)
	{
		int32 StartSample = FMath::RoundToInt(Note.Start * kAMSampleRate);
		int32 NoteSamples = FMath::RoundToInt(Note.Dur * kAMSampleRate);
		for (int32 i = 0; i < NoteSamples && (StartSample + i) < NumSamples; i++)
		{
			float t = (float)i / (float)kAMSampleRate;
			float Envelope = FMath::Exp(-t * 4.f);
			float Sample = FMath::Sin(2.f * PI * Note.Freq * t) * 0.4f;
			Sample += FMath::Sin(2.f * PI * Note.Freq * 2.f * t) * 0.28f;
			Sample += FMath::Sin(2.f * PI * Note.Freq * 3.f * t) * 0.18f;
			Sample += FMath::Sin(2.f * PI * Note.Freq * 4.f * t) * 0.08f;
			Sample += FMath::Sin(2.f * PI * Note.Freq * 5.f * t) * 0.04f;
			Buffer[StartSample + i] += Sample * Note.Amp * Envelope;
		}
	}

	AddReverb(Buffer, kAMSampleRate, 60.f, 0.3f);
	AddReverb(Buffer, kAMSampleRate, 120.f, 0.18f);
	AddReverb(Buffer, kAMSampleRate, 200.f, 0.08f);
	return FloatBufferToPCM(Buffer);
}

TArray<uint8> APingPongAudioManager::GenerateCrowdCheerPCM()
{
	int32 NumSamples = FMath::RoundToInt(kAMSampleRate * CrowdCheerDuration);
	TArray<float> Buffer;
	Buffer.SetNumZeroed(NumSamples);

	for (int32 i = 0; i < NumSamples; i++)
	{
		float t = (float)i / (float)kAMSampleRate;
		float Envelope = FMath::Sin(PI * t / CrowdCheerDuration);
		Envelope *= Envelope;
		Envelope *= (t < 0.2f) ? (t / 0.2f) : 1.f;

		float Noise = FMath::RandRange(-1.f, 1.f);
		float Resonance = 0.f;
		Resonance += FMath::Sin(2.f * PI * 250.f * t + FMath::RandRange(-0.2f, 0.2f)) * 0.12f;
		Resonance += FMath::Sin(2.f * PI * 450.f * t + FMath::RandRange(-0.2f, 0.2f)) * 0.1f;
		Resonance += FMath::Sin(2.f * PI * 700.f * t + FMath::RandRange(-0.15f, 0.15f)) * 0.08f;
		Resonance += FMath::Sin(2.f * PI * 1100.f * t + FMath::RandRange(-0.15f, 0.15f)) * 0.06f;
		Resonance += FMath::Sin(2.f * PI * 1800.f * t + FMath::RandRange(-0.1f, 0.1f)) * 0.03f;

		float Clap = 0.f;
		if (FMath::RandRange(0.f, 1.f) < 0.005f) Clap = FMath::RandRange(0.3f, 0.6f);

		float Whistle = 0.f;
		if (FMath::Sin(2.f * PI * 0.8f * t) > 0.9f)
			Whistle = FMath::Sin(2.f * PI * 2800.f * t) * 0.04f;

		Buffer[i] = (Noise * 0.35f + Resonance + Clap + Whistle) * Envelope * 0.55f;
	}

	AddReverb(Buffer, kAMSampleRate, 30.f, 0.2f);
	AddReverb(Buffer, kAMSampleRate, 80.f, 0.1f);
	return FloatBufferToPCM(Buffer);
}

TArray<uint8> APingPongAudioManager::GenerateAmbientLoopPCM()
{
	int32 NumSamples = FMath::RoundToInt(kAMSampleRate * AmbientDuration);
	TArray<float> Buffer;
	Buffer.SetNumZeroed(NumSamples);

	for (int32 i = 0; i < NumSamples; i++)
	{
		float t = (float)i / (float)kAMSampleRate;
		float Noise = FMath::RandRange(-1.f, 1.f) * 0.06f;
		float Mod = 0.6f + 0.4f * FMath::Sin(2.f * PI * 0.2f * t);
		float Mod2 = 0.8f + 0.2f * FMath::Sin(2.f * PI * 0.35f * t + 1.5f);
		float Resonance = FMath::Sin(2.f * PI * 100.f * t) * 0.015f;
		Resonance += FMath::Sin(2.f * PI * 200.f * t) * 0.01f;
		Resonance += FMath::Sin(2.f * PI * 350.f * t) * 0.005f;

		float Impulse = 0.f;
		if (FMath::RandRange(0.f, 1.f) < 0.0003f) Impulse = FMath::RandRange(-0.15f, 0.15f);
		float Squeak = 0.f;
		if (FMath::RandRange(0.f, 1.f) < 0.00005f) Squeak = FMath::Sin(2.f * PI * 3500.f * t) * 0.03f;

		float FadeIn = FMath::Min(t / 0.8f, 1.f);
		float FadeOut = FMath::Min((AmbientDuration - t) / 0.8f, 1.f);
		Buffer[i] = (Noise + Resonance + Impulse + Squeak) * Mod * Mod2 * FadeIn * FadeOut;
	}

	return FloatBufferToPCM(Buffer);
}

TArray<uint8> APingPongAudioManager::GenerateWhistlePCM()
{
	int32 NumSamples = FMath::RoundToInt(kAMSampleRate * WhistleDuration);
	TArray<float> Buffer;
	Buffer.SetNumZeroed(NumSamples);

	for (int32 i = 0; i < NumSamples; i++)
	{
		float t = (float)i / (float)kAMSampleRate;
		float Envelope;
		if (t < 0.02f)
			Envelope = t / 0.02f;
		else if (t < 0.35f)
			Envelope = 1.0f;
		else
			Envelope = FMath::Exp(-(t - 0.35f) * 12.f);

		float FreqMod = 1.f + FMath::Sin(2.f * PI * 8.f * t) * 0.01f;
		float Sample = FMath::Sin(2.f * PI * 3200.f * FreqMod * t) * 0.5f;
		Sample += FMath::Sin(2.f * PI * 6400.f * FreqMod * t) * 0.2f;
		Sample += FMath::Sin(2.f * PI * 9600.f * FreqMod * t) * 0.08f;
		Sample += FMath::RandRange(-1.f, 1.f) * 0.06f * Envelope;
		Buffer[i] = Sample * Envelope * 0.6f;
	}

	AddReverb(Buffer, kAMSampleRate, 50.f, 0.15f);
	return FloatBufferToPCM(Buffer);
}

TArray<uint8> APingPongAudioManager::GenerateRallyTensionPCM()
{
	int32 NumSamples = FMath::RoundToInt(kAMSampleRate * RallyTensionDuration);
	TArray<float> Buffer;
	Buffer.SetNumZeroed(NumSamples);

	for (int32 i = 0; i < NumSamples; i++)
	{
		float t = (float)i / (float)kAMSampleRate;
		float Progress = t / RallyTensionDuration;
		float Freq = 200.f + Progress * 600.f;
		float Volume = 0.1f + Progress * 0.3f;
		float Pulse = 0.7f + 0.3f * FMath::Sin(2.f * PI * (3.f + Progress * 5.f) * t);
		float Sample = FMath::Sin(2.f * PI * Freq * t) * 0.4f;
		Sample += FMath::Sin(2.f * PI * Freq * 1.5f * t) * 0.15f;
		Sample += FMath::RandRange(-1.f, 1.f) * 0.03f * Progress;
		float FadeIn = FMath::Min(t / 0.3f, 1.f);
		float FadeOut = FMath::Min((RallyTensionDuration - t) / 0.2f, 1.f);
		Buffer[i] = Sample * Volume * Pulse * FadeIn * FadeOut;
	}

	return FloatBufferToPCM(Buffer);
}

TArray<uint8> APingPongAudioManager::GeneratePaddleHitPCM()
{
	// Crisp rubber thwack - same high quality as ball's own sound
	int32 NumSamples = FMath::RoundToInt(kAMSampleRate * PaddleHitDuration_AM);
	TArray<float> Buffer;
	Buffer.SetNumZeroed(NumSamples);

	// Sharp transient click
	int32 ClickSamples = FMath::Min(FMath::RoundToInt(kAMSampleRate * 0.0006f), NumSamples);
	for (int32 i = 0; i < ClickSamples; i++)
	{
		float t = (float)i / (float)ClickSamples;
		Buffer[i] += 1.1f * (1.f - t) * (1.f - t);
	}

	// Primary rubber resonance
	for (int32 i = 0; i < NumSamples; i++)
	{
		float t = (float)i / (float)kAMSampleRate;
		Buffer[i] += FMath::Sin(2.f * PI * 1200.f * t) * 0.8f * FMath::Exp(-t * 30.f);
		Buffer[i] += FMath::Sin(2.f * PI * 2000.f * t) * 0.45f * FMath::Exp(-t * 45.f);
		Buffer[i] += FMath::Sin(2.f * PI * 3200.f * t) * 0.25f * FMath::Exp(-t * 70.f);
		Buffer[i] += FMath::Sin(2.f * PI * 600.f * t) * 0.2f * FMath::Exp(-t * 25.f);
		Buffer[i] += FMath::RandRange(-1.f, 1.f) * 0.3f * FMath::Exp(-t * 350.f);
	}

	AddReverb(Buffer, kAMSampleRate, 20.f, 0.08f);
	return FloatBufferToPCM(Buffer);
}

TArray<uint8> APingPongAudioManager::GenerateBallBouncePCM()
{
	// Table surface woody tock
	int32 NumSamples = FMath::RoundToInt(kAMSampleRate * BallBounceDuration);
	TArray<float> Buffer;
	Buffer.SetNumZeroed(NumSamples);

	int32 ClickSamples = FMath::Min(FMath::RoundToInt(kAMSampleRate * 0.0008f), NumSamples);
	for (int32 i = 0; i < ClickSamples; i++)
	{
		float t = (float)i / (float)ClickSamples;
		Buffer[i] += 1.0f * (1.f - t) * (1.f - t);
	}

	for (int32 i = 0; i < NumSamples; i++)
	{
		float t = (float)i / (float)kAMSampleRate;
		Buffer[i] += FMath::Sin(2.f * PI * 820.f * t) * 0.7f * FMath::Exp(-t * 40.f);
		Buffer[i] += FMath::Sin(2.f * PI * 1640.f * t) * 0.4f * FMath::Exp(-t * 50.f);
		Buffer[i] += FMath::Sin(2.f * PI * 4200.f * t) * 0.25f * FMath::Exp(-t * 250.f);
		Buffer[i] += FMath::RandRange(-1.f, 1.f) * 0.3f * FMath::Exp(-t * 500.f);
	}

	AddReverb(Buffer, kAMSampleRate, 25.f, 0.1f);
	return FloatBufferToPCM(Buffer);
}

// ============================================================
// AMBIENT LOOP (USoundWaveProcedural with re-queue on underflow)
// ============================================================

void APingPongAudioManager::OnAmbientUnderflow(USoundWaveProcedural* InWave, int32 SamplesNeeded)
{
	if (InWave && AmbientPCM.Num() > 0)
	{
		InWave->QueueAudio(AmbientPCM.GetData(), AmbientPCM.Num());
	}
}

// ============================================================
// PUBLIC PLAYBACK FUNCTIONS
// ============================================================

void APingPongAudioManager::PlayPaddleHitSound()
{
	PlayPCMOnce(PaddleHitPCM, PaddleHitDuration_AM, SoundVolume, FMath::RandRange(0.92f, 1.08f));
}

void APingPongAudioManager::PlayBallBounceSound()
{
	PlayPCMOnce(BallBouncePCM, BallBounceDuration, SoundVolume * 0.8f, FMath::RandRange(0.88f, 1.12f));
}

void APingPongAudioManager::PlayScoreSound()
{
	PlayPCMOnce(ScorePCM, ScoreDuration, SoundVolume, 1.0f);
	PlayPCMOnce(CrowdCheerPCM, CrowdCheerDuration, SoundVolume * 0.5f, FMath::RandRange(0.9f, 1.1f));
}

void APingPongAudioManager::PlayGameOverSound()
{
	PlayPCMOnce(GameOverPCM, GameOverDuration, SoundVolume, 1.0f);
}

void APingPongAudioManager::PlayCrowdCheerSound()
{
	PlayPCMOnce(CrowdCheerPCM, CrowdCheerDuration, SoundVolume * 0.6f, FMath::RandRange(0.9f, 1.1f));
}

void APingPongAudioManager::PlayWhistleSound()
{
	PlayPCMOnce(WhistlePCM, WhistleDuration, SoundVolume * 0.5f, FMath::RandRange(0.95f, 1.05f));
}

void APingPongAudioManager::PlayRallyTensionSound()
{
	PlayPCMOnce(RallyTensionPCM, RallyTensionDuration, SoundVolume * 0.25f, 1.0f);
}

void APingPongAudioManager::StartAmbientSound()
{
	if (AmbientAudioComponent || AmbientPCM.Num() == 0) return;

	AmbientWave = NewObject<USoundWaveProcedural>(this);
	AmbientWave->SetSampleRate(kAMSampleRate);
	AmbientWave->NumChannels = 1;
	AmbientWave->Duration = INDEFINITELY_LOOPING_DURATION;
	AmbientWave->SoundGroup = SOUNDGROUP_Music;
	AmbientWave->bLooping = true;
	AmbientWave->QueueAudio(AmbientPCM.GetData(), AmbientPCM.Num());

	// Re-queue when buffer runs out (seamless loop)
	AmbientWave->OnSoundWaveProceduralUnderflow.BindUObject(this, &APingPongAudioManager::OnAmbientUnderflow);

	AmbientAudioComponent = UGameplayStatics::SpawnSound2D(this, AmbientWave, SoundVolume * 0.3f);
}

void APingPongAudioManager::StopAmbientSound()
{
	if (AmbientAudioComponent)
	{
		AmbientAudioComponent->Stop();
		AmbientAudioComponent = nullptr;
	}
	if (AmbientWave)
	{
		AmbientWave->OnSoundWaveProceduralUnderflow.Unbind();
		AmbientWave = nullptr;
	}
}
