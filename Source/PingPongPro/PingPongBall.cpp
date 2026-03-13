#include "PingPongBall.h"
#include "PingPongPaddle.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "Sound/SoundWaveProcedural.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"

static const int32 kSampleRate = 44100;

APingPongBall::APingPongBall()
{
	PrimaryActorTick.bCanEverTick = true;

	// Sphere collision for realistic round bounces
	CollisionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionSphere"));
	RootComponent = CollisionSphere;
	CollisionSphere->SetSphereRadius(20.f);
	CollisionSphere->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	CollisionSphere->SetCollisionProfileName(TEXT("BlockAllDynamic"));
	CollisionSphere->SetNotifyRigidBodyCollision(true);

	BallMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BallMesh"));
	BallMesh->SetupAttachment(CollisionSphere);
	BallMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	BallMesh->SetRelativeScale3D(FVector(0.4f, 0.4f, 0.4f));

	static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	if (SphereMesh.Succeeded())
	{
		BallMesh->SetStaticMesh(SphereMesh.Object);
	}

	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement"));
	ProjectileMovement->SetUpdatedComponent(CollisionSphere);
	ProjectileMovement->InitialSpeed = InitialSpeed;
	ProjectileMovement->MaxSpeed = MaxSpeed;

	// Realistic ping pong physics
	ProjectileMovement->bShouldBounce = true;
	ProjectileMovement->Bounciness = 0.92f;
	ProjectileMovement->Friction = 0.02f;
	ProjectileMovement->ProjectileGravityScale = 0.4f;
	ProjectileMovement->bRotationFollowsVelocity = true;
	ProjectileMovement->bIsSliding = false;
}

// ============================================================
// PCM GENERATION HELPERS
// ============================================================

TArray<uint8> APingPongBall::FloatBufferToPCM(const TArray<float>& Buffer)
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

void APingPongBall::PlayPCMOnce(const TArray<uint8>& PCM, float Duration, float Volume, float Pitch) const
{
	if (PCM.Num() == 0) return;

	USoundWaveProcedural* Wave = NewObject<USoundWaveProcedural>(GetTransientPackage());
	Wave->SetSampleRate(kSampleRate);
	Wave->NumChannels = 1;
	Wave->Duration = Duration;
	Wave->SoundGroup = SOUNDGROUP_Effects;
	Wave->bLooping = false;
	Wave->QueueAudio(PCM.GetData(), PCM.Num());

	UGameplayStatics::PlaySound2D(const_cast<APingPongBall*>(this), Wave, Volume, Pitch);
}

void APingPongBall::AddSineWave(TArray<float>& Buffer, int32 SampleRate, float Frequency, float Amplitude, float StartTime, float Duration, float DecayRate)
{
	int32 StartSample = FMath::RoundToInt(StartTime * SampleRate);
	int32 NumSamples = FMath::RoundToInt(Duration * SampleRate);

	for (int32 i = 0; i < NumSamples && (StartSample + i) < Buffer.Num(); i++)
	{
		float t = (float)i / (float)SampleRate;
		float Envelope = FMath::Exp(-t * DecayRate);
		Buffer[StartSample + i] += FMath::Sin(2.f * PI * Frequency * t) * Amplitude * Envelope;
	}
}

void APingPongBall::AddNoiseBurst(TArray<float>& Buffer, int32 SampleRate, float Amplitude, float StartTime, float Duration, float DecayRate)
{
	int32 StartSample = FMath::RoundToInt(StartTime * SampleRate);
	int32 NumSamples = FMath::RoundToInt(Duration * SampleRate);

	for (int32 i = 0; i < NumSamples && (StartSample + i) < Buffer.Num(); i++)
	{
		float t = (float)i / (float)SampleRate;
		float Envelope = FMath::Exp(-t * DecayRate);
		Buffer[StartSample + i] += FMath::RandRange(-1.f, 1.f) * Amplitude * Envelope;
	}
}

void APingPongBall::AddClickTransient(TArray<float>& Buffer, int32 SampleRate, float Amplitude, float Duration)
{
	int32 NumSamples = FMath::RoundToInt(Duration * SampleRate);
	for (int32 i = 0; i < NumSamples && i < Buffer.Num(); i++)
	{
		float t = (float)i / (float)NumSamples;
		Buffer[i] += Amplitude * (1.f - t) * (1.f - t);
	}
}

void APingPongBall::AddReverb(TArray<float>& Buffer, int32 SampleRate, float DelayMs, float Decay)
{
	int32 DelaySamples = FMath::RoundToInt(SampleRate * DelayMs / 1000.f);
	if (DelaySamples <= 0 || DelaySamples >= Buffer.Num()) return;
	for (int32 i = DelaySamples; i < Buffer.Num(); i++)
	{
		Buffer[i] += Buffer[i - DelaySamples] * Decay;
	}
}

// ============================================================
// REALISTIC PING PONG SOUNDS (PCM)
// ============================================================

TArray<uint8> APingPongBall::GenerateTableBouncePCM()
{
	float Duration = TableBounceDuration;
	int32 NumSamples = FMath::RoundToInt(kSampleRate * Duration);
	TArray<float> Buffer;
	Buffer.SetNumZeroed(NumSamples);

	AddClickTransient(Buffer, kSampleRate, 1.0f, 0.0008f);
	AddSineWave(Buffer, kSampleRate, 820.f, 0.7f, 0.0f, Duration, 40.f);
	AddSineWave(Buffer, kSampleRate, 1640.f, 0.4f, 0.0f, Duration, 50.f);
	AddSineWave(Buffer, kSampleRate, 2460.f, 0.2f, 0.0f, Duration, 65.f);
	AddSineWave(Buffer, kSampleRate, 3280.f, 0.1f, 0.0f, 0.06f, 90.f);
	AddSineWave(Buffer, kSampleRate, 4200.f, 0.25f, 0.0f, 0.015f, 250.f);
	AddSineWave(Buffer, kSampleRate, 400.f, 0.15f, 0.0f, 0.08f, 35.f);
	AddSineWave(Buffer, kSampleRate, 6800.f, 0.08f, 0.0f, 0.008f, 400.f);
	AddNoiseBurst(Buffer, kSampleRate, 0.3f, 0.0f, 0.006f, 500.f);
	AddNoiseBurst(Buffer, kSampleRate, 0.12f, 0.003f, 0.015f, 200.f);
	AddReverb(Buffer, kSampleRate, 25.f, 0.1f);

	return FloatBufferToPCM(Buffer);
}

TArray<uint8> APingPongBall::GeneratePaddleHitPCM()
{
	float Duration = PaddleHitDuration;
	int32 NumSamples = FMath::RoundToInt(kSampleRate * Duration);
	TArray<float> Buffer;
	Buffer.SetNumZeroed(NumSamples);

	AddClickTransient(Buffer, kSampleRate, 1.1f, 0.0006f);
	AddSineWave(Buffer, kSampleRate, 1200.f, 0.8f, 0.0f, Duration, 30.f);
	AddSineWave(Buffer, kSampleRate, 2000.f, 0.45f, 0.0f, Duration, 45.f);
	AddSineWave(Buffer, kSampleRate, 3200.f, 0.25f, 0.0f, 0.06f, 70.f);
	AddSineWave(Buffer, kSampleRate, 5500.f, 0.18f, 0.0f, 0.012f, 300.f);
	AddSineWave(Buffer, kSampleRate, 600.f, 0.2f, 0.001f, 0.1f, 25.f);
	AddSineWave(Buffer, kSampleRate, 8000.f, 0.08f, 0.0f, 0.005f, 500.f);
	AddNoiseBurst(Buffer, kSampleRate, 0.35f, 0.0f, 0.01f, 350.f);
	AddNoiseBurst(Buffer, kSampleRate, 0.15f, 0.004f, 0.035f, 80.f);
	AddNoiseBurst(Buffer, kSampleRate, 0.05f, 0.01f, 0.05f, 50.f);
	AddReverb(Buffer, kSampleRate, 20.f, 0.08f);

	return FloatBufferToPCM(Buffer);
}

TArray<uint8> APingPongBall::GenerateWallBouncePCM()
{
	float Duration = WallBounceDuration;
	int32 NumSamples = FMath::RoundToInt(kSampleRate * Duration);
	TArray<float> Buffer;
	Buffer.SetNumZeroed(NumSamples);

	AddSineWave(Buffer, kSampleRate, 180.f, 0.5f, 0.0f, Duration, 20.f);
	AddSineWave(Buffer, kSampleRate, 250.f, 0.6f, 0.0f, Duration, 28.f);
	AddSineWave(Buffer, kSampleRate, 500.f, 0.3f, 0.0f, Duration, 45.f);
	AddSineWave(Buffer, kSampleRate, 350.f, 0.2f, 0.0f, 0.1f, 30.f);
	AddSineWave(Buffer, kSampleRate, 100.f, 0.15f, 0.0f, 0.15f, 15.f);
	AddNoiseBurst(Buffer, kSampleRate, 0.2f, 0.0f, 0.012f, 250.f);
	AddReverb(Buffer, kSampleRate, 40.f, 0.2f);
	AddReverb(Buffer, kSampleRate, 85.f, 0.1f);

	return FloatBufferToPCM(Buffer);
}

TArray<uint8> APingPongBall::GenerateNetHitPCM()
{
	float Duration = NetHitDuration;
	int32 NumSamples = FMath::RoundToInt(kSampleRate * Duration);
	TArray<float> Buffer;
	Buffer.SetNumZeroed(NumSamples);

	AddSineWave(Buffer, kSampleRate, 600.f, 0.5f, 0.0f, Duration, 15.f);
	AddSineWave(Buffer, kSampleRate, 1215.f, 0.35f, 0.0f, Duration, 14.f);
	AddSineWave(Buffer, kSampleRate, 1830.f, 0.22f, 0.0f, Duration, 18.f);
	AddSineWave(Buffer, kSampleRate, 2455.f, 0.12f, 0.0f, 0.2f, 25.f);
	AddSineWave(Buffer, kSampleRate, 3100.f, 0.1f, 0.0f, 0.1f, 35.f);
	AddSineWave(Buffer, kSampleRate, 4600.f, 0.06f, 0.0f, 0.06f, 50.f);
	AddSineWave(Buffer, kSampleRate, 300.f, 0.15f, 0.0f, 0.2f, 12.f);
	AddNoiseBurst(Buffer, kSampleRate, 0.15f, 0.0f, 0.05f, 50.f);
	AddNoiseBurst(Buffer, kSampleRate, 0.08f, 0.02f, 0.06f, 35.f);
	AddNoiseBurst(Buffer, kSampleRate, 0.04f, 0.05f, 0.08f, 25.f);
	AddReverb(Buffer, kSampleRate, 15.f, 0.12f);

	return FloatBufferToPCM(Buffer);
}

TArray<uint8> APingPongBall::GenerateSwooshPCM()
{
	float Duration = SwooshDuration;
	int32 NumSamples = FMath::RoundToInt(kSampleRate * Duration);
	TArray<float> Buffer;
	Buffer.SetNumZeroed(NumSamples);

	for (int32 i = 0; i < NumSamples; i++)
	{
		float t = (float)i / (float)kSampleRate;
		float Progress = t / Duration;
		float Envelope = FMath::Sin(PI * Progress);
		Envelope *= Envelope;
		float CenterFreq = 800.f + Progress * 2000.f;
		float Noise = FMath::RandRange(-1.f, 1.f);
		float Band = FMath::Sin(2.f * PI * CenterFreq * t) * Noise * 0.5f;
		Band += FMath::Sin(2.f * PI * (CenterFreq * 1.5f) * t) * Noise * 0.2f;
		Buffer[i] = (Band * 0.6f + Noise * 0.15f) * Envelope * 0.25f;
	}

	return FloatBufferToPCM(Buffer);
}

// ============================================================

void APingPongBall::BeginPlay()
{
	Super::BeginPlay();

	// Pre-generate all PCM buffers once at startup
	TableBouncePCM = GenerateTableBouncePCM();
	PaddleHitPCM   = GeneratePaddleHitPCM();
	WallBouncePCM  = GenerateWallBouncePCM();
	NetHitPCM      = GenerateNetHitPCM();
	SwooshPCM      = GenerateSwooshPCM();

	// White ball (ITTF tournament standard)
	if (BallMesh)
	{
		UMaterialInterface* BaseMat = BallMesh->GetMaterial(0);
		if (BaseMat)
		{
			UMaterialInstanceDynamic* BallMat = UMaterialInstanceDynamic::Create(BaseMat, this);
			BallMat->SetVectorParameterValue(TEXT("BaseColor"), FLinearColor(0.95f, 0.95f, 0.95f, 1.0f));
			BallMat->SetScalarParameterValue(TEXT("Roughness"), 0.3f);
			BallMesh->SetMaterial(0, BallMat);
		}
	}

	if (ProjectileMovement)
	{
		ProjectileMovement->OnProjectileBounce.AddDynamic(this, &APingPongBall::OnBounce);
	}

	RallyCount = 0;
	ResetBall();
}

void APingPongBall::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	UpdateBallPhysics();

	if (SwooshCooldown > 0.f)
	{
		SwooshCooldown -= DeltaTime;
	}

	// Swoosh when ball moves fast
	if (ProjectileMovement && SwooshPCM.Num() > 0 && SwooshCooldown <= 0.f)
	{
		float Speed = ProjectileMovement->Velocity.Size();
		if (Speed > MaxSpeed * 0.6f)
		{
			float Volume = FMath::Clamp((Speed - MaxSpeed * 0.6f) / (MaxSpeed * 0.4f), 0.1f, 0.4f);
			PlayPCMOnce(SwooshPCM, SwooshDuration, Volume, FMath::RandRange(0.85f, 1.15f));
			SwooshCooldown = 0.3f;
		}
	}
}

void APingPongBall::UpdateBallPhysics()
{
	if (!ProjectileMovement) return;

	float HorizontalSpeed = FVector(ProjectileMovement->Velocity.X, ProjectileMovement->Velocity.Y, 0.f).Size();

	if (HorizontalSpeed > 0.f && HorizontalSpeed < InitialSpeed * 0.4f)
	{
		FVector HorizontalDir = FVector(ProjectileMovement->Velocity.X, ProjectileMovement->Velocity.Y, 0.f).GetSafeNormal();
		if (HorizontalDir.IsNearlyZero())
		{
			HorizontalDir = FVector(FMath::RandBool() ? 1.f : -1.f, FMath::RandRange(-0.3f, 0.3f), 0.f).GetSafeNormal();
		}
		ProjectileMovement->Velocity.X = HorizontalDir.X * InitialSpeed * 0.6f;
		ProjectileMovement->Velocity.Y = HorizontalDir.Y * InitialSpeed * 0.6f;
	}

	float AbsX = FMath::Abs(ProjectileMovement->Velocity.X);
	if (HorizontalSpeed > 0.f && AbsX < HorizontalSpeed * 0.15f)
	{
		float SignX = ProjectileMovement->Velocity.X >= 0.f ? 1.f : -1.f;
		ProjectileMovement->Velocity.X = SignX * HorizontalSpeed * 0.35f;
		float NewY = FMath::Sqrt(FMath::Max(0.f, HorizontalSpeed * HorizontalSpeed - ProjectileMovement->Velocity.X * ProjectileMovement->Velocity.X));
		ProjectileMovement->Velocity.Y = FMath::Sign(ProjectileMovement->Velocity.Y) * NewY;
	}

	if (GetActorLocation().Z < -500.f)
	{
		ResetBall();
	}

	if (GetActorLocation().Z < 30.f && FMath::Abs(ProjectileMovement->Velocity.Z) < 30.f)
	{
		ProjectileMovement->Velocity.Z = 300.f;
	}
}

void APingPongBall::ResetBall()
{
	SetActorLocation(FVector(FMath::RandBool() ? -800.f : 800.f, 0.f, 500.f));

	float DirectionX = GetActorLocation().X > 0.f ? -1.f : 1.f;
	float RandomY = FMath::RandRange(-0.2f, 0.2f);
	FVector Direction = FVector(DirectionX * 0.8f, RandomY, 0.3f).GetSafeNormal();

	if (ProjectileMovement)
	{
		ProjectileMovement->Velocity = Direction * InitialSpeed;
		ProjectileMovement->SetUpdatedComponent(CollisionSphere);
	}

	RallyCount = 0;
}

void APingPongBall::OnBounce(const FHitResult& ImpactResult, const FVector& ImpactVelocity)
{
	if (!ProjectileMovement) return;

	if (APingPongPaddle* Paddle = Cast<APingPongPaddle>(ImpactResult.GetActor()))
	{
		if (PaddleHitPCM.Num() > 0)
		{
			float SpeedFactor = FMath::Clamp(ImpactVelocity.Size() / MaxSpeed, 0.5f, 1.2f);
			PlayPCMOnce(PaddleHitPCM, PaddleHitDuration, SpeedFactor, FMath::RandRange(0.92f, 1.08f));
		}
		RallyCount++;
		OnHitByPaddle(Paddle);
		return;
	}

	if (ImpactResult.ImpactNormal.Z > 0.7f)
	{
		// Table surface - woody tock
		if (TableBouncePCM.Num() > 0)
		{
			float SpeedFactor = FMath::Clamp(ImpactVelocity.Size() / MaxSpeed, 0.4f, 1.0f);
			PlayPCMOnce(TableBouncePCM, TableBounceDuration, 0.8f * SpeedFactor, FMath::RandRange(0.88f, 1.12f));
		}

		float MinBounceZ = 250.f;
		if (ProjectileMovement->Velocity.Z < MinBounceZ)
		{
			ProjectileMovement->Velocity.Z = MinBounceZ;
		}
	}
	else
	{
		float HitX = ImpactResult.ImpactPoint.X;
		if (FMath::Abs(HitX) < 50.f && NetHitPCM.Num() > 0)
		{
			PlayPCMOnce(NetHitPCM, NetHitDuration, 0.7f, FMath::RandRange(0.85f, 1.15f));
		}
		else if (WallBouncePCM.Num() > 0)
		{
			PlayPCMOnce(WallBouncePCM, WallBounceDuration, 0.5f, FMath::RandRange(0.8f, 1.2f));
		}
	}
}

void APingPongBall::OnHitByPaddle(APingPongPaddle* Paddle)
{
	if (!Paddle || !ProjectileMovement) return;

	FVector BallLoc = GetActorLocation();
	FVector PaddleLoc = Paddle->GetActorLocation();
	FVector BallToPaddle = BallLoc - PaddleLoc;

	float PaddleWidth = 200.f;
	float HitFactorY = FMath::Clamp(BallToPaddle.Y / PaddleWidth, -1.f, 1.f);

	float DirectionX = (PaddleLoc.X < 0.f) ? 1.f : -1.f;

	float MaxAngle = FMath::DegreesToRadians(45.f);
	float AngleY = HitFactorY * MaxAngle;

	FVector NewDirection = FVector(
		DirectionX * FMath::Cos(AngleY),
		FMath::Sin(AngleY),
		0.f
	).GetSafeNormal();

	float CurrentHorizontalSpeed = FVector(ProjectileMovement->Velocity.X, ProjectileMovement->Velocity.Y, 0.f).Size();
	float NewSpeed = FMath::Min(CurrentHorizontalSpeed + SpeedIncrement, MaxSpeed);

	ProjectileMovement->Velocity.X = NewDirection.X * NewSpeed;
	ProjectileMovement->Velocity.Y = NewDirection.Y * NewSpeed;

	float UpwardForce = FMath::RandRange(500.f, 700.f);
	ProjectileMovement->Velocity.Z = UpwardForce;

	FVector NewLocation = BallLoc;
	NewLocation.X += DirectionX * 80.f;
	if (NewLocation.Z < 80.f) NewLocation.Z = 80.f;
	SetActorLocation(NewLocation);
}
