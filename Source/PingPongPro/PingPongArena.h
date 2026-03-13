#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PingPongArena.generated.h"

class UBoxComponent;
class UStaticMeshComponent;
class UPointLightComponent;
class USpotLightComponent;
class UMaterialInstanceDynamic;

UCLASS()
class PINGPONGPRO_API APingPongArena : public AActor
{
	GENERATED_BODY()

public:
	APingPongArena();

	virtual void BeginPlay() override;

	// === TABLE ===
	UPROPERTY(VisibleAnywhere, Category = "Table")
	UStaticMeshComponent* TableTop;

	UPROPERTY(VisibleAnywhere, Category = "Table")
	UBoxComponent* TableCollision;

	UPROPERTY(VisibleAnywhere, Category = "Table")
	UStaticMeshComponent* TableSideLeft;

	UPROPERTY(VisibleAnywhere, Category = "Table")
	UStaticMeshComponent* TableSideRight;

	UPROPERTY(VisibleAnywhere, Category = "Table")
	UStaticMeshComponent* TableSideFront;

	UPROPERTY(VisibleAnywhere, Category = "Table")
	UStaticMeshComponent* TableSideBack;

	// Table lines
	UPROPERTY(VisibleAnywhere, Category = "Table")
	UStaticMeshComponent* CenterLine;

	UPROPERTY(VisibleAnywhere, Category = "Table")
	UStaticMeshComponent* EndLine1;

	UPROPERTY(VisibleAnywhere, Category = "Table")
	UStaticMeshComponent* EndLine2;

	UPROPERTY(VisibleAnywhere, Category = "Table")
	UStaticMeshComponent* SideLine1;

	UPROPERTY(VisibleAnywhere, Category = "Table")
	UStaticMeshComponent* SideLine2;

	// === NET ===
	UPROPERTY(VisibleAnywhere, Category = "Net")
	UStaticMeshComponent* NetMesh;

	UPROPERTY(VisibleAnywhere, Category = "Net")
	UBoxComponent* NetCollision;

	UPROPERTY(VisibleAnywhere, Category = "Net")
	UStaticMeshComponent* NetPostLeft;

	UPROPERTY(VisibleAnywhere, Category = "Net")
	UStaticMeshComponent* NetPostRight;

	// === TABLE LEGS ===
	UPROPERTY(VisibleAnywhere, Category = "Table")
	UStaticMeshComponent* Leg1;

	UPROPERTY(VisibleAnywhere, Category = "Table")
	UStaticMeshComponent* Leg2;

	UPROPERTY(VisibleAnywhere, Category = "Table")
	UStaticMeshComponent* Leg3;

	UPROPERTY(VisibleAnywhere, Category = "Table")
	UStaticMeshComponent* Leg4;

	// === FLOOR & PLAYING AREA ===
	UPROPERTY(VisibleAnywhere, Category = "Environment")
	UStaticMeshComponent* Floor;

	// Championship blue playing court platform (raised area under table)
	UPROPERTY(VisibleAnywhere, Category = "Environment")
	UStaticMeshComponent* PlayingPlatform;

	// === BACKDROP CURTAIN WALLS (close to playing area, championship style) ===
	UPROPERTY(VisibleAnywhere, Category = "Environment")
	UStaticMeshComponent* BackWall;

	UPROPERTY(VisibleAnywhere, Category = "Environment")
	UStaticMeshComponent* FrontWall;

	UPROPERTY(VisibleAnywhere, Category = "Environment")
	UStaticMeshComponent* LeftWall;

	UPROPERTY(VisibleAnywhere, Category = "Environment")
	UStaticMeshComponent* RightWall;

	// === CEILING ===
	UPROPERTY(VisibleAnywhere, Category = "Environment")
	UStaticMeshComponent* Ceiling;

	// === OVERHEAD LIGHTING GANTRY (championship style) ===
	UPROPERTY(VisibleAnywhere, Category = "Environment")
	UStaticMeshComponent* LightGantry;       // Main horizontal gantry beam

	UPROPERTY(VisibleAnywhere, Category = "Environment")
	UStaticMeshComponent* GantryArm1;        // Left arm of gantry

	UPROPERTY(VisibleAnywhere, Category = "Environment")
	UStaticMeshComponent* GantryArm2;        // Right arm of gantry

	// === CHAMPIONSHIP BARRIER BOARDS ===
	UPROPERTY(VisibleAnywhere, Category = "Environment")
	UStaticMeshComponent* BarrierLeft;

	UPROPERTY(VisibleAnywhere, Category = "Environment")
	UStaticMeshComponent* BarrierRight;

	UPROPERTY(VisibleAnywhere, Category = "Environment")
	UStaticMeshComponent* BarrierFront;

	UPROPERTY(VisibleAnywhere, Category = "Environment")
	UStaticMeshComponent* BarrierBack;

	// === SCOREBOARDS ===
	UPROPERTY(VisibleAnywhere, Category = "Environment")
	UStaticMeshComponent* ScoreboardLeft;       // End wall scoreboard (Player 1 side)

	UPROPERTY(VisibleAnywhere, Category = "Environment")
	UStaticMeshComponent* ScoreboardRight;      // End wall scoreboard (Player 2 side)

	UPROPERTY(VisibleAnywhere, Category = "Environment")
	UStaticMeshComponent* MainScoreboardPanel;  // Overhead hanging center display

	// === SPECTATOR STANDS ===
	UPROPERTY(VisibleAnywhere, Category = "Environment")
	UStaticMeshComponent* SeatingLeft;

	UPROPERTY(VisibleAnywhere, Category = "Environment")
	UStaticMeshComponent* SeatingRight;

	// === FLOOR MARKINGS ===
	UPROPERTY(VisibleAnywhere, Category = "Environment")
	UStaticMeshComponent* FloorLine1;

	UPROPERTY(VisibleAnywhere, Category = "Environment")
	UStaticMeshComponent* FloorLine2;

	UPROPERTY(VisibleAnywhere, Category = "Environment")
	UStaticMeshComponent* FloorLine3;

	UPROPERTY(VisibleAnywhere, Category = "Environment")
	UStaticMeshComponent* FloorLine4;

	// === SPONSOR BOARDS ===
	UPROPERTY(VisibleAnywhere, Category = "Environment")
	UStaticMeshComponent* SponsorBack1;

	UPROPERTY(VisibleAnywhere, Category = "Environment")
	UStaticMeshComponent* SponsorBack2;

	UPROPERTY(VisibleAnywhere, Category = "Environment")
	UStaticMeshComponent* SponsorFront1;

	UPROPERTY(VisibleAnywhere, Category = "Environment")
	UStaticMeshComponent* SponsorFront2;

	// Outer building walls (far back)
	UPROPERTY(VisibleAnywhere, Category = "Environment")
	UStaticMeshComponent* OuterWallLeft;

	UPROPERTY(VisibleAnywhere, Category = "Environment")
	UStaticMeshComponent* OuterWallRight;

	UPROPERTY(VisibleAnywhere, Category = "Environment")
	UStaticMeshComponent* OuterWallBack;

	UPROPERTY(VisibleAnywhere, Category = "Environment")
	UStaticMeshComponent* OuterWallFront;

	// === COLLISION WALLS ===
	UPROPERTY(VisibleAnywhere, Category = "Collision")
	UBoxComponent* TopWallCollision;

	UPROPERTY(VisibleAnywhere, Category = "Collision")
	UBoxComponent* BottomWallCollision;

	// ============================================================
	// LIGHTING - Championship gantry overhead style
	// ============================================================

	// 6 overhead spotlights on the gantry (focused on the table)
	UPROPERTY(VisibleAnywhere, Category = "Lighting")
	USpotLightComponent* GantrySpot1;

	UPROPERTY(VisibleAnywhere, Category = "Lighting")
	USpotLightComponent* GantrySpot2;

	UPROPERTY(VisibleAnywhere, Category = "Lighting")
	USpotLightComponent* GantrySpot3;

	UPROPERTY(VisibleAnywhere, Category = "Lighting")
	USpotLightComponent* GantrySpot4;

	UPROPERTY(VisibleAnywhere, Category = "Lighting")
	USpotLightComponent* GantrySpot5;

	UPROPERTY(VisibleAnywhere, Category = "Lighting")
	USpotLightComponent* GantrySpot6;

	// Wide ambient fill light (subtle)
	UPROPERTY(VisibleAnywhere, Category = "Lighting")
	UPointLightComponent* AmbientFill;

	// Player 1 side accent (cool blue)
	UPROPERTY(VisibleAnywhere, Category = "Lighting")
	UPointLightComponent* AccentBlue1;

	UPROPERTY(VisibleAnywhere, Category = "Lighting")
	UPointLightComponent* AccentBlue2;

	// Player 2 side accent (warm red)
	UPROPERTY(VisibleAnywhere, Category = "Lighting")
	UPointLightComponent* AccentRed1;

	UPROPERTY(VisibleAnywhere, Category = "Lighting")
	UPointLightComponent* AccentRed2;

	// Scoreboard backlight (emissive fill)
	UPROPERTY(VisibleAnywhere, Category = "Lighting")
	UPointLightComponent* ScoreboardGlow;

	// Under-table subtle rim light
	UPROPERTY(VisibleAnywhere, Category = "Lighting")
	UPointLightComponent* UnderTableLight;

	// LED ceiling strips (emissive rim)
	UPROPERTY(VisibleAnywhere, Category = "Environment")
	UStaticMeshComponent* LEDRimLeft;

	UPROPERTY(VisibleAnywhere, Category = "Environment")
	UStaticMeshComponent* LEDRimRight;

	UPROPERTY(VisibleAnywhere, Category = "Environment")
	UStaticMeshComponent* LEDRimFront;

	UPROPERTY(VisibleAnywhere, Category = "Environment")
	UStaticMeshComponent* LEDRimBack;

private:
	void ApplyMaterials();
	UMaterialInstanceDynamic* CreateColorMaterial(UStaticMeshComponent* Mesh, FLinearColor Color, float Metallic = 0.f, float Roughness = 0.5f);
	UMaterialInstanceDynamic* CreateEmissiveMaterial(UStaticMeshComponent* Mesh, FLinearColor Color, float EmissiveStrength = 5.f);
};
