#include "PingPongArena.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/SpotLightComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "Materials/MaterialInstanceDynamic.h"

// ============================================================
//  PING PONG PRO  -  Championship Arena
//  Inspired by WTT/ITTF professional venues (Paris 2024 style)
//
//  Scale reference: table is 4400 x 6000 UU  (real: 274 x 152.5 cm)
//  => ~1600 UU per meter
// ============================================================

APingPongArena::APingPongArena()
{
	PrimaryActorTick.bCanEverTick = false;

	USceneComponent* Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent = Root;

	// Load engine basic meshes
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderMesh(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	UStaticMesh* CubeObj = CubeMesh.Succeeded() ? CubeMesh.Object : nullptr;
	UStaticMesh* CylObj  = CylinderMesh.Succeeded() ? CylinderMesh.Object : nullptr;

	// ============================================================
	// OUTER ARENA BUILDING  (far walls, high ceiling)
	// ============================================================
	OuterWallLeft = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("OuterWallLeft"));
	OuterWallLeft->SetupAttachment(Root);
	OuterWallLeft->SetRelativeLocation(FVector(-14000.f, 0.f, 4000.f));
	OuterWallLeft->SetRelativeScale3D(FVector(0.4f, 300.f, 120.f));
	OuterWallLeft->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CubeObj) OuterWallLeft->SetStaticMesh(CubeObj);

	OuterWallRight = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("OuterWallRight"));
	OuterWallRight->SetupAttachment(Root);
	OuterWallRight->SetRelativeLocation(FVector(14000.f, 0.f, 4000.f));
	OuterWallRight->SetRelativeScale3D(FVector(0.4f, 300.f, 120.f));
	OuterWallRight->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CubeObj) OuterWallRight->SetStaticMesh(CubeObj);

	OuterWallBack = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("OuterWallBack"));
	OuterWallBack->SetupAttachment(Root);
	OuterWallBack->SetRelativeLocation(FVector(0.f, -14000.f, 4000.f));
	OuterWallBack->SetRelativeScale3D(FVector(300.f, 0.4f, 120.f));
	OuterWallBack->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CubeObj) OuterWallBack->SetStaticMesh(CubeObj);

	OuterWallFront = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("OuterWallFront"));
	OuterWallFront->SetupAttachment(Root);
	OuterWallFront->SetRelativeLocation(FVector(0.f, 14000.f, 4000.f));
	OuterWallFront->SetRelativeScale3D(FVector(300.f, 0.4f, 120.f));
	OuterWallFront->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CubeObj) OuterWallFront->SetStaticMesh(CubeObj);

	// ============================================================
	// MAIN ARENA FLOOR  (dark charcoal sports surface)
	// ============================================================
	Floor = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Floor"));
	Floor->SetupAttachment(Root);
	Floor->SetRelativeLocation(FVector(0.f, 0.f, -560.f));
	Floor->SetRelativeScale3D(FVector(280.f, 280.f, 0.2f));
	Floor->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CubeObj) Floor->SetStaticMesh(CubeObj);

	// ============================================================
	// CHAMPIONSHIP BLUE PLAYING PLATFORM
	// (the raised blue court surface under and around the table)
	// ============================================================
	PlayingPlatform = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PlayingPlatform"));
	PlayingPlatform->SetupAttachment(Root);
	PlayingPlatform->SetRelativeLocation(FVector(0.f, 0.f, -545.f));
	PlayingPlatform->SetRelativeScale3D(FVector(70.f, 95.f, 0.15f));
	PlayingPlatform->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CubeObj) PlayingPlatform->SetStaticMesh(CubeObj);

	// ============================================================
	// FLOOR MARKINGS  (playing area boundary lines on platform)
	// ============================================================
	FloorLine1 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("FloorLine1"));
	FloorLine1->SetupAttachment(Root);
	FloorLine1->SetRelativeLocation(FVector(-3300.f, 0.f, -532.f));
	FloorLine1->SetRelativeScale3D(FVector(0.05f, 90.f, 0.02f));
	FloorLine1->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CubeObj) FloorLine1->SetStaticMesh(CubeObj);

	FloorLine2 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("FloorLine2"));
	FloorLine2->SetupAttachment(Root);
	FloorLine2->SetRelativeLocation(FVector(3300.f, 0.f, -532.f));
	FloorLine2->SetRelativeScale3D(FVector(0.05f, 90.f, 0.02f));
	FloorLine2->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CubeObj) FloorLine2->SetStaticMesh(CubeObj);

	FloorLine3 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("FloorLine3"));
	FloorLine3->SetupAttachment(Root);
	FloorLine3->SetRelativeLocation(FVector(0.f, -4500.f, -532.f));
	FloorLine3->SetRelativeScale3D(FVector(65.f, 0.05f, 0.02f));
	FloorLine3->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CubeObj) FloorLine3->SetStaticMesh(CubeObj);

	FloorLine4 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("FloorLine4"));
	FloorLine4->SetupAttachment(Root);
	FloorLine4->SetRelativeLocation(FVector(0.f, 4500.f, -532.f));
	FloorLine4->SetRelativeScale3D(FVector(65.f, 0.05f, 0.02f));
	FloorLine4->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CubeObj) FloorLine4->SetStaticMesh(CubeObj);

	// ============================================================
	// TABLE TOP  -  ITTF regulation blue
	// ============================================================
	TableTop = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TableTop"));
	TableTop->SetupAttachment(Root);
	TableTop->SetRelativeLocation(FVector(0.f, 0.f, 0.f));
	TableTop->SetRelativeScale3D(FVector(40.f, 60.f, 0.5f));
	TableTop->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CubeObj) TableTop->SetStaticMesh(CubeObj);

	TableCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("TableCollision"));
	TableCollision->SetupAttachment(Root);
	TableCollision->SetRelativeLocation(FVector(0.f, 0.f, -25.f));
	TableCollision->SetBoxExtent(FVector(2200.f, 3200.f, 50.f));
	TableCollision->SetCollisionProfileName(TEXT("BlockAll"));

	// Table white edge trim
	TableSideLeft = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TableSideLeft"));
	TableSideLeft->SetupAttachment(Root);
	TableSideLeft->SetRelativeLocation(FVector(-2000.f, 0.f, -10.f));
	TableSideLeft->SetRelativeScale3D(FVector(0.25f, 60.f, 0.7f));
	TableSideLeft->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CubeObj) TableSideLeft->SetStaticMesh(CubeObj);

	TableSideRight = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TableSideRight"));
	TableSideRight->SetupAttachment(Root);
	TableSideRight->SetRelativeLocation(FVector(2000.f, 0.f, -10.f));
	TableSideRight->SetRelativeScale3D(FVector(0.25f, 60.f, 0.7f));
	TableSideRight->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CubeObj) TableSideRight->SetStaticMesh(CubeObj);

	TableSideFront = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TableSideFront"));
	TableSideFront->SetupAttachment(Root);
	TableSideFront->SetRelativeLocation(FVector(0.f, 3000.f, -10.f));
	TableSideFront->SetRelativeScale3D(FVector(40.f, 0.25f, 0.7f));
	TableSideFront->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CubeObj) TableSideFront->SetStaticMesh(CubeObj);

	TableSideBack = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TableSideBack"));
	TableSideBack->SetupAttachment(Root);
	TableSideBack->SetRelativeLocation(FVector(0.f, -3000.f, -10.f));
	TableSideBack->SetRelativeScale3D(FVector(40.f, 0.25f, 0.7f));
	TableSideBack->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CubeObj) TableSideBack->SetStaticMesh(CubeObj);

	// Table regulation white lines
	CenterLine = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("CenterLine"));
	CenterLine->SetupAttachment(Root);
	CenterLine->SetRelativeLocation(FVector(0.f, 0.f, 14.f));
	CenterLine->SetRelativeScale3D(FVector(40.f, 0.05f, 0.02f));
	CenterLine->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CubeObj) CenterLine->SetStaticMesh(CubeObj);

	EndLine1 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("EndLine1"));
	EndLine1->SetupAttachment(Root);
	EndLine1->SetRelativeLocation(FVector(-1980.f, 0.f, 14.f));
	EndLine1->SetRelativeScale3D(FVector(0.05f, 59.f, 0.02f));
	EndLine1->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CubeObj) EndLine1->SetStaticMesh(CubeObj);

	EndLine2 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("EndLine2"));
	EndLine2->SetupAttachment(Root);
	EndLine2->SetRelativeLocation(FVector(1980.f, 0.f, 14.f));
	EndLine2->SetRelativeScale3D(FVector(0.05f, 59.f, 0.02f));
	EndLine2->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CubeObj) EndLine2->SetStaticMesh(CubeObj);

	SideLine1 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("SideLine1"));
	SideLine1->SetupAttachment(Root);
	SideLine1->SetRelativeLocation(FVector(0.f, 2980.f, 14.f));
	SideLine1->SetRelativeScale3D(FVector(39.5f, 0.05f, 0.02f));
	SideLine1->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CubeObj) SideLine1->SetStaticMesh(CubeObj);

	SideLine2 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("SideLine2"));
	SideLine2->SetupAttachment(Root);
	SideLine2->SetRelativeLocation(FVector(0.f, -2980.f, 14.f));
	SideLine2->SetRelativeScale3D(FVector(39.5f, 0.05f, 0.02f));
	SideLine2->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CubeObj) SideLine2->SetStaticMesh(CubeObj);

	// ============================================================
	// NET  (visual + collision)
	// ============================================================
	NetMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("NetMesh"));
	NetMesh->SetupAttachment(Root);
	NetMesh->SetRelativeLocation(FVector(0.f, 0.f, 100.f));
	NetMesh->SetRelativeScale3D(FVector(0.07f, 62.f, 1.5f));
	NetMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CubeObj) NetMesh->SetStaticMesh(CubeObj);

	NetCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("NetCollision"));
	NetCollision->SetupAttachment(Root);
	NetCollision->SetRelativeLocation(FVector(0.f, 0.f, 100.f));
	NetCollision->SetBoxExtent(FVector(10.f, 3200.f, 100.f));
	NetCollision->SetCollisionProfileName(TEXT("BlockAll"));

	NetPostLeft = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("NetPostLeft"));
	NetPostLeft->SetupAttachment(Root);
	NetPostLeft->SetRelativeLocation(FVector(0.f, -3100.f, 80.f));
	NetPostLeft->SetRelativeScale3D(FVector(0.12f, 0.12f, 1.6f));
	NetPostLeft->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CylObj) NetPostLeft->SetStaticMesh(CylObj);

	NetPostRight = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("NetPostRight"));
	NetPostRight->SetupAttachment(Root);
	NetPostRight->SetRelativeLocation(FVector(0.f, 3100.f, 80.f));
	NetPostRight->SetRelativeScale3D(FVector(0.12f, 0.12f, 1.6f));
	NetPostRight->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CylObj) NetPostRight->SetStaticMesh(CylObj);

	// ============================================================
	// TABLE LEGS  (metallic, slim & modern)
	// ============================================================
	Leg1 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Leg1"));
	Leg1->SetupAttachment(Root);
	Leg1->SetRelativeLocation(FVector(-1800.f, -2800.f, -280.f));
	Leg1->SetRelativeScale3D(FVector(0.22f, 0.22f, 5.f));
	Leg1->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CylObj) Leg1->SetStaticMesh(CylObj);

	Leg2 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Leg2"));
	Leg2->SetupAttachment(Root);
	Leg2->SetRelativeLocation(FVector(1800.f, -2800.f, -280.f));
	Leg2->SetRelativeScale3D(FVector(0.22f, 0.22f, 5.f));
	Leg2->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CylObj) Leg2->SetStaticMesh(CylObj);

	Leg3 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Leg3"));
	Leg3->SetupAttachment(Root);
	Leg3->SetRelativeLocation(FVector(-1800.f, 2800.f, -280.f));
	Leg3->SetRelativeScale3D(FVector(0.22f, 0.22f, 5.f));
	Leg3->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CylObj) Leg3->SetStaticMesh(CylObj);

	Leg4 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Leg4"));
	Leg4->SetupAttachment(Root);
	Leg4->SetRelativeLocation(FVector(1800.f, 2800.f, -280.f));
	Leg4->SetRelativeScale3D(FVector(0.22f, 0.22f, 5.f));
	Leg4->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CylObj) Leg4->SetStaticMesh(CylObj);

	// ============================================================
	// CHAMPIONSHIP BACKDROP CURTAIN WALLS
	// (Dark navy, close to playing area - like WTT tournaments)
	// ============================================================
	BackWall = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BackWall"));
	BackWall->SetupAttachment(Root);
	BackWall->SetRelativeLocation(FVector(0.f, -7500.f, 1500.f));
	BackWall->SetRelativeScale3D(FVector(180.f, 0.5f, 65.f));
	BackWall->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CubeObj) BackWall->SetStaticMesh(CubeObj);

	FrontWall = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("FrontWall"));
	FrontWall->SetupAttachment(Root);
	FrontWall->SetRelativeLocation(FVector(0.f, 7500.f, 1500.f));
	FrontWall->SetRelativeScale3D(FVector(180.f, 0.5f, 65.f));
	FrontWall->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CubeObj) FrontWall->SetStaticMesh(CubeObj);

	LeftWall = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LeftWall"));
	LeftWall->SetupAttachment(Root);
	LeftWall->SetRelativeLocation(FVector(-7500.f, 0.f, 1500.f));
	LeftWall->SetRelativeScale3D(FVector(0.5f, 150.f, 65.f));
	LeftWall->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CubeObj) LeftWall->SetStaticMesh(CubeObj);

	RightWall = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RightWall"));
	RightWall->SetupAttachment(Root);
	RightWall->SetRelativeLocation(FVector(7500.f, 0.f, 1500.f));
	RightWall->SetRelativeScale3D(FVector(0.5f, 150.f, 65.f));
	RightWall->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CubeObj) RightWall->SetStaticMesh(CubeObj);

	// ============================================================
	// CEILING  (dark, high arena ceiling)
	// ============================================================
	Ceiling = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Ceiling"));
	Ceiling->SetupAttachment(Root);
	Ceiling->SetRelativeLocation(FVector(0.f, 0.f, 7200.f));
	Ceiling->SetRelativeScale3D(FVector(300.f, 300.f, 0.3f));
	Ceiling->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CubeObj) Ceiling->SetStaticMesh(CubeObj);

	// ============================================================
	// CHAMPIONSHIP BARRIER BOARDS
	// (Official ITTF style: bright blue, 75cm tall around court)
	// ============================================================
	BarrierLeft = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BarrierLeft"));
	BarrierLeft->SetupAttachment(Root);
	BarrierLeft->SetRelativeLocation(FVector(-3600.f, 0.f, -430.f));
	BarrierLeft->SetRelativeScale3D(FVector(0.18f, 90.f, 2.2f));
	BarrierLeft->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CubeObj) BarrierLeft->SetStaticMesh(CubeObj);

	BarrierRight = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BarrierRight"));
	BarrierRight->SetupAttachment(Root);
	BarrierRight->SetRelativeLocation(FVector(3600.f, 0.f, -430.f));
	BarrierRight->SetRelativeScale3D(FVector(0.18f, 90.f, 2.2f));
	BarrierRight->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CubeObj) BarrierRight->SetStaticMesh(CubeObj);

	BarrierFront = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BarrierFront"));
	BarrierFront->SetupAttachment(Root);
	BarrierFront->SetRelativeLocation(FVector(0.f, 5400.f, -430.f));
	BarrierFront->SetRelativeScale3D(FVector(72.f, 0.18f, 2.2f));
	BarrierFront->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CubeObj) BarrierFront->SetStaticMesh(CubeObj);

	BarrierBack = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BarrierBack"));
	BarrierBack->SetupAttachment(Root);
	BarrierBack->SetRelativeLocation(FVector(0.f, -5400.f, -430.f));
	BarrierBack->SetRelativeScale3D(FVector(72.f, 0.18f, 2.2f));
	BarrierBack->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CubeObj) BarrierBack->SetStaticMesh(CubeObj);

	// ============================================================
	// OVERHEAD LIGHTING GANTRY  (championship tournament style)
	// Main horizontal beam running across the table
	// ============================================================
	LightGantry = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LightGantry"));
	LightGantry->SetupAttachment(Root);
	LightGantry->SetRelativeLocation(FVector(0.f, 0.f, 4800.f));
	LightGantry->SetRelativeScale3D(FVector(2.0f, 85.f, 1.2f));  // Long horizontal bar
	LightGantry->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CubeObj) LightGantry->SetStaticMesh(CubeObj);

	// Left arm connecting gantry to wall
	GantryArm1 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("GantryArm1"));
	GantryArm1->SetupAttachment(Root);
	GantryArm1->SetRelativeLocation(FVector(-3500.f, 0.f, 5800.f));
	GantryArm1->SetRelativeScale3D(FVector(1.0f, 1.0f, 25.f));
	GantryArm1->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CylObj) GantryArm1->SetStaticMesh(CylObj);

	// Right arm
	GantryArm2 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("GantryArm2"));
	GantryArm2->SetupAttachment(Root);
	GantryArm2->SetRelativeLocation(FVector(3500.f, 0.f, 5800.f));
	GantryArm2->SetRelativeScale3D(FVector(1.0f, 1.0f, 25.f));
	GantryArm2->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CylObj) GantryArm2->SetStaticMesh(CylObj);

	// ============================================================
	// LED RIM STRIPS  (ceiling edge emissive, cool cyan/blue)
	// ============================================================
	LEDRimLeft = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LEDRimLeft"));
	LEDRimLeft->SetupAttachment(Root);
	LEDRimLeft->SetRelativeLocation(FVector(-7300.f, 0.f, 7000.f));
	LEDRimLeft->SetRelativeScale3D(FVector(0.12f, 295.f, 0.12f));
	LEDRimLeft->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CubeObj) LEDRimLeft->SetStaticMesh(CubeObj);

	LEDRimRight = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LEDRimRight"));
	LEDRimRight->SetupAttachment(Root);
	LEDRimRight->SetRelativeLocation(FVector(7300.f, 0.f, 7000.f));
	LEDRimRight->SetRelativeScale3D(FVector(0.12f, 295.f, 0.12f));
	LEDRimRight->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CubeObj) LEDRimRight->SetStaticMesh(CubeObj);

	LEDRimFront = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LEDRimFront"));
	LEDRimFront->SetupAttachment(Root);
	LEDRimFront->SetRelativeLocation(FVector(0.f, 7300.f, 7000.f));
	LEDRimFront->SetRelativeScale3D(FVector(148.f, 0.12f, 0.12f));
	LEDRimFront->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CubeObj) LEDRimFront->SetStaticMesh(CubeObj);

	LEDRimBack = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LEDRimBack"));
	LEDRimBack->SetupAttachment(Root);
	LEDRimBack->SetRelativeLocation(FVector(0.f, -7300.f, 7000.f));
	LEDRimBack->SetRelativeScale3D(FVector(148.f, 0.12f, 0.12f));
	LEDRimBack->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CubeObj) LEDRimBack->SetStaticMesh(CubeObj);

	// ============================================================
	// SCOREBOARDS
	// ============================================================
	// End-wall scoreboards (one on each side of table along X axis)
	ScoreboardLeft = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ScoreboardLeft"));
	ScoreboardLeft->SetupAttachment(Root);
	ScoreboardLeft->SetRelativeLocation(FVector(-6800.f, 0.f, 800.f));
	ScoreboardLeft->SetRelativeScale3D(FVector(0.5f, 30.f, 14.f));
	ScoreboardLeft->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CubeObj) ScoreboardLeft->SetStaticMesh(CubeObj);

	ScoreboardRight = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ScoreboardRight"));
	ScoreboardRight->SetupAttachment(Root);
	ScoreboardRight->SetRelativeLocation(FVector(6800.f, 0.f, 800.f));
	ScoreboardRight->SetRelativeScale3D(FVector(0.5f, 30.f, 14.f));
	ScoreboardRight->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CubeObj) ScoreboardRight->SetStaticMesh(CubeObj);

	// Main overhead hanging scoreboard (above center of table)
	MainScoreboardPanel = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MainScoreboardPanel"));
	MainScoreboardPanel->SetupAttachment(Root);
	MainScoreboardPanel->SetRelativeLocation(FVector(0.f, 0.f, 3800.f));
	MainScoreboardPanel->SetRelativeScale3D(FVector(1.5f, 45.f, 10.f));
	MainScoreboardPanel->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CubeObj) MainScoreboardPanel->SetStaticMesh(CubeObj);

	// ============================================================
	// SPONSOR BOARDS  (on the long backdrop walls)
	// ============================================================
	SponsorBack1 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("SponsorBack1"));
	SponsorBack1->SetupAttachment(Root);
	SponsorBack1->SetRelativeLocation(FVector(-3500.f, -7480.f, 1000.f));
	SponsorBack1->SetRelativeScale3D(FVector(30.f, 0.1f, 8.f));
	SponsorBack1->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CubeObj) SponsorBack1->SetStaticMesh(CubeObj);

	SponsorBack2 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("SponsorBack2"));
	SponsorBack2->SetupAttachment(Root);
	SponsorBack2->SetRelativeLocation(FVector(3500.f, -7480.f, 1000.f));
	SponsorBack2->SetRelativeScale3D(FVector(30.f, 0.1f, 8.f));
	SponsorBack2->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CubeObj) SponsorBack2->SetStaticMesh(CubeObj);

	SponsorFront1 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("SponsorFront1"));
	SponsorFront1->SetupAttachment(Root);
	SponsorFront1->SetRelativeLocation(FVector(-3500.f, 7480.f, 1000.f));
	SponsorFront1->SetRelativeScale3D(FVector(30.f, 0.1f, 8.f));
	SponsorFront1->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CubeObj) SponsorFront1->SetStaticMesh(CubeObj);

	SponsorFront2 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("SponsorFront2"));
	SponsorFront2->SetupAttachment(Root);
	SponsorFront2->SetRelativeLocation(FVector(3500.f, 7480.f, 1000.f));
	SponsorFront2->SetRelativeScale3D(FVector(30.f, 0.1f, 8.f));
	SponsorFront2->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CubeObj) SponsorFront2->SetStaticMesh(CubeObj);

	// ============================================================
	// SPECTATOR SEATING  (tiered stands on both long sides)
	// ============================================================
	SeatingLeft = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("SeatingLeft"));
	SeatingLeft->SetupAttachment(Root);
	SeatingLeft->SetRelativeLocation(FVector(-10000.f, 0.f, 500.f));
	SeatingLeft->SetRelativeScale3D(FVector(40.f, 250.f, 25.f));
	SeatingLeft->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CubeObj) SeatingLeft->SetStaticMesh(CubeObj);

	SeatingRight = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("SeatingRight"));
	SeatingRight->SetupAttachment(Root);
	SeatingRight->SetRelativeLocation(FVector(10000.f, 0.f, 500.f));
	SeatingRight->SetRelativeScale3D(FVector(40.f, 250.f, 25.f));
	SeatingRight->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CubeObj) SeatingRight->SetStaticMesh(CubeObj);

	// ============================================================
	// GAME BOUNDARY COLLISIONS
	// ============================================================
	TopWallCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("TopWallCollision"));
	TopWallCollision->SetupAttachment(Root);
	TopWallCollision->SetRelativeLocation(FVector(0.f, 3300.f, 300.f));
	TopWallCollision->SetBoxExtent(FVector(2300.f, 50.f, 600.f));
	TopWallCollision->SetCollisionProfileName(TEXT("BlockAll"));

	BottomWallCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("BottomWallCollision"));
	BottomWallCollision->SetupAttachment(Root);
	BottomWallCollision->SetRelativeLocation(FVector(0.f, -3300.f, 300.f));
	BottomWallCollision->SetBoxExtent(FVector(2300.f, 50.f, 600.f));
	BottomWallCollision->SetCollisionProfileName(TEXT("BlockAll"));

	// ============================================================
	// LIGHTING  -  Championship gantry-style overhead setup
	// 6 spots arranged in a line above the table (same as WTT events)
	// ============================================================
	const float GantryZ = 4600.f;
	const float SpotIntensity = 1200000.f;
	const FLinearColor SpotColor(1.0f, 0.97f, 0.93f);  // Crisp neutral white (5500K)

	GantrySpot1 = CreateDefaultSubobject<USpotLightComponent>(TEXT("GantrySpot1"));
	GantrySpot1->SetupAttachment(Root);
	GantrySpot1->SetRelativeLocation(FVector(0.f, -2500.f, GantryZ));
	GantrySpot1->SetRelativeRotation(FRotator(-88.f, 0.f, 0.f));
	GantrySpot1->Intensity = SpotIntensity;
	GantrySpot1->AttenuationRadius = 9000.f;
	GantrySpot1->InnerConeAngle = 14.f;
	GantrySpot1->OuterConeAngle = 28.f;
	GantrySpot1->SetLightColor(SpotColor);

	GantrySpot2 = CreateDefaultSubobject<USpotLightComponent>(TEXT("GantrySpot2"));
	GantrySpot2->SetupAttachment(Root);
	GantrySpot2->SetRelativeLocation(FVector(0.f, -1200.f, GantryZ));
	GantrySpot2->SetRelativeRotation(FRotator(-88.f, 0.f, 0.f));
	GantrySpot2->Intensity = SpotIntensity;
	GantrySpot2->AttenuationRadius = 9000.f;
	GantrySpot2->InnerConeAngle = 14.f;
	GantrySpot2->OuterConeAngle = 28.f;
	GantrySpot2->SetLightColor(SpotColor);

	GantrySpot3 = CreateDefaultSubobject<USpotLightComponent>(TEXT("GantrySpot3"));
	GantrySpot3->SetupAttachment(Root);
	GantrySpot3->SetRelativeLocation(FVector(0.f, 0.f, GantryZ));
	GantrySpot3->SetRelativeRotation(FRotator(-88.f, 0.f, 0.f));
	GantrySpot3->Intensity = SpotIntensity;
	GantrySpot3->AttenuationRadius = 9000.f;
	GantrySpot3->InnerConeAngle = 14.f;
	GantrySpot3->OuterConeAngle = 28.f;
	GantrySpot3->SetLightColor(SpotColor);

	GantrySpot4 = CreateDefaultSubobject<USpotLightComponent>(TEXT("GantrySpot4"));
	GantrySpot4->SetupAttachment(Root);
	GantrySpot4->SetRelativeLocation(FVector(0.f, 1200.f, GantryZ));
	GantrySpot4->SetRelativeRotation(FRotator(-88.f, 0.f, 0.f));
	GantrySpot4->Intensity = SpotIntensity;
	GantrySpot4->AttenuationRadius = 9000.f;
	GantrySpot4->InnerConeAngle = 14.f;
	GantrySpot4->OuterConeAngle = 28.f;
	GantrySpot4->SetLightColor(SpotColor);

	GantrySpot5 = CreateDefaultSubobject<USpotLightComponent>(TEXT("GantrySpot5"));
	GantrySpot5->SetupAttachment(Root);
	GantrySpot5->SetRelativeLocation(FVector(0.f, 2500.f, GantryZ));
	GantrySpot5->SetRelativeRotation(FRotator(-88.f, 0.f, 0.f));
	GantrySpot5->Intensity = SpotIntensity;
	GantrySpot5->AttenuationRadius = 9000.f;
	GantrySpot5->InnerConeAngle = 14.f;
	GantrySpot5->OuterConeAngle = 28.f;
	GantrySpot5->SetLightColor(SpotColor);

	GantrySpot6 = CreateDefaultSubobject<USpotLightComponent>(TEXT("GantrySpot6"));
	GantrySpot6->SetupAttachment(Root);
	GantrySpot6->SetRelativeLocation(FVector(0.f, 0.f, GantryZ + 400.f));
	GantrySpot6->SetRelativeRotation(FRotator(-88.f, 0.f, 0.f));
	GantrySpot6->Intensity = SpotIntensity * 0.6f;
	GantrySpot6->AttenuationRadius = 16000.f;
	GantrySpot6->InnerConeAngle = 25.f;
	GantrySpot6->OuterConeAngle = 50.f;
	GantrySpot6->SetLightColor(FLinearColor(0.85f, 0.90f, 1.0f));  // Slight cool fill

	// Wide ambient fill (very dim, just so seating area isn't pitch black)
	AmbientFill = CreateDefaultSubobject<UPointLightComponent>(TEXT("AmbientFill"));
	AmbientFill->SetupAttachment(Root);
	AmbientFill->SetRelativeLocation(FVector(0.f, 0.f, 6000.f));
	AmbientFill->Intensity = 80000.f;
	AmbientFill->AttenuationRadius = 30000.f;
	AmbientFill->SetLightColor(FLinearColor(0.4f, 0.45f, 0.6f));

	// Player 1 side (left / negative X) - cool blue accent
	AccentBlue1 = CreateDefaultSubobject<UPointLightComponent>(TEXT("AccentBlue1"));
	AccentBlue1->SetupAttachment(Root);
	AccentBlue1->SetRelativeLocation(FVector(-5500.f, -2000.f, 300.f));
	AccentBlue1->Intensity = 200000.f;
	AccentBlue1->AttenuationRadius = 7000.f;
	AccentBlue1->SetLightColor(FLinearColor(0.05f, 0.25f, 1.0f));

	AccentBlue2 = CreateDefaultSubobject<UPointLightComponent>(TEXT("AccentBlue2"));
	AccentBlue2->SetupAttachment(Root);
	AccentBlue2->SetRelativeLocation(FVector(-5500.f, 2000.f, 300.f));
	AccentBlue2->Intensity = 200000.f;
	AccentBlue2->AttenuationRadius = 7000.f;
	AccentBlue2->SetLightColor(FLinearColor(0.05f, 0.25f, 1.0f));

	// Player 2 side (right / positive X) - warm red accent
	AccentRed1 = CreateDefaultSubobject<UPointLightComponent>(TEXT("AccentRed1"));
	AccentRed1->SetupAttachment(Root);
	AccentRed1->SetRelativeLocation(FVector(5500.f, -2000.f, 300.f));
	AccentRed1->Intensity = 200000.f;
	AccentRed1->AttenuationRadius = 7000.f;
	AccentRed1->SetLightColor(FLinearColor(1.0f, 0.12f, 0.08f));

	AccentRed2 = CreateDefaultSubobject<UPointLightComponent>(TEXT("AccentRed2"));
	AccentRed2->SetupAttachment(Root);
	AccentRed2->SetRelativeLocation(FVector(5500.f, 2000.f, 300.f));
	AccentRed2->Intensity = 200000.f;
	AccentRed2->AttenuationRadius = 7000.f;
	AccentRed2->SetLightColor(FLinearColor(1.0f, 0.12f, 0.08f));

	// Scoreboard glow
	ScoreboardGlow = CreateDefaultSubobject<UPointLightComponent>(TEXT("ScoreboardGlow"));
	ScoreboardGlow->SetupAttachment(Root);
	ScoreboardGlow->SetRelativeLocation(FVector(0.f, 0.f, 3800.f));
	ScoreboardGlow->Intensity = 150000.f;
	ScoreboardGlow->AttenuationRadius = 6000.f;
	ScoreboardGlow->SetLightColor(FLinearColor(0.3f, 0.6f, 1.0f));

	// Under-table subtle blue rim
	UnderTableLight = CreateDefaultSubobject<UPointLightComponent>(TEXT("UnderTableLight"));
	UnderTableLight->SetupAttachment(Root);
	UnderTableLight->SetRelativeLocation(FVector(0.f, 0.f, -350.f));
	UnderTableLight->Intensity = 60000.f;
	UnderTableLight->AttenuationRadius = 4000.f;
	UnderTableLight->SetLightColor(FLinearColor(0.2f, 0.5f, 1.0f));
}

// ============================================================
void APingPongArena::BeginPlay()
{
	Super::BeginPlay();
	ApplyMaterials();
}

// ============================================================
// MATERIAL HELPERS
// ============================================================

UMaterialInstanceDynamic* APingPongArena::CreateColorMaterial(UStaticMeshComponent* Mesh, FLinearColor Color, float Metallic, float Roughness)
{
	if (!Mesh) return nullptr;
	UMaterialInterface* BaseMat = Mesh->GetMaterial(0);
	if (!BaseMat) return nullptr;
	UMaterialInstanceDynamic* DynMat = UMaterialInstanceDynamic::Create(BaseMat, this);
	DynMat->SetVectorParameterValue(TEXT("BaseColor"), Color);
	if (Metallic > 0.f) DynMat->SetScalarParameterValue(TEXT("Metallic"), Metallic);
	if (Roughness != 0.5f) DynMat->SetScalarParameterValue(TEXT("Roughness"), Roughness);
	Mesh->SetMaterial(0, DynMat);
	return DynMat;
}

UMaterialInstanceDynamic* APingPongArena::CreateEmissiveMaterial(UStaticMeshComponent* Mesh, FLinearColor Color, float EmissiveStrength)
{
	if (!Mesh) return nullptr;
	UMaterialInterface* BaseMat = Mesh->GetMaterial(0);
	if (!BaseMat) return nullptr;
	UMaterialInstanceDynamic* DynMat = UMaterialInstanceDynamic::Create(BaseMat, this);
	DynMat->SetVectorParameterValue(TEXT("BaseColor"), Color * 0.1f);
	DynMat->SetVectorParameterValue(TEXT("EmissiveColor"), Color * EmissiveStrength);
	DynMat->SetScalarParameterValue(TEXT("Roughness"), 0.15f);
	Mesh->SetMaterial(0, DynMat);
	return DynMat;
}

// ============================================================
// APPLY MATERIALS  -  Championship WTT/ITTF color palette
// ============================================================
void APingPongArena::ApplyMaterials()
{
	// --- TABLE SURFACE: ITTF Official Blue (#0050A0 approx) ---
	FLinearColor ITTFBlue(0.0f, 0.19f, 0.63f, 1.0f);
	CreateColorMaterial(TableTop, ITTFBlue, 0.02f, 0.18f);

	// --- TABLE WHITE EDGE TRIM ---
	FLinearColor PureWhite(0.96f, 0.96f, 0.96f, 1.0f);
	CreateColorMaterial(TableSideLeft,  PureWhite, 0.0f, 0.35f);
	CreateColorMaterial(TableSideRight, PureWhite, 0.0f, 0.35f);
	CreateColorMaterial(TableSideFront, PureWhite, 0.0f, 0.35f);
	CreateColorMaterial(TableSideBack,  PureWhite, 0.0f, 0.35f);

	// --- TABLE REGULATION LINES: White ---
	CreateColorMaterial(CenterLine, PureWhite, 0.0f, 0.25f);
	CreateColorMaterial(EndLine1,   PureWhite, 0.0f, 0.25f);
	CreateColorMaterial(EndLine2,   PureWhite, 0.0f, 0.25f);
	CreateColorMaterial(SideLine1,  PureWhite, 0.0f, 0.25f);
	CreateColorMaterial(SideLine2,  PureWhite, 0.0f, 0.25f);

	// --- NET: Dark grey mesh ---
	FLinearColor NetDark(0.08f, 0.08f, 0.08f, 1.0f);
	CreateColorMaterial(NetMesh, NetDark, 0.0f, 0.9f);

	// --- NET POSTS: Polished chrome ---
	FLinearColor ChromeWhite(0.85f, 0.85f, 0.88f, 1.0f);
	CreateColorMaterial(NetPostLeft,  ChromeWhite, 0.95f, 0.1f);
	CreateColorMaterial(NetPostRight, ChromeWhite, 0.95f, 0.1f);

	// --- TABLE LEGS: Brushed aluminum ---
	FLinearColor BrushedMetal(0.55f, 0.55f, 0.58f, 1.0f);
	CreateColorMaterial(Leg1, BrushedMetal, 0.75f, 0.3f);
	CreateColorMaterial(Leg2, BrushedMetal, 0.75f, 0.3f);
	CreateColorMaterial(Leg3, BrushedMetal, 0.75f, 0.3f);
	CreateColorMaterial(Leg4, BrushedMetal, 0.75f, 0.3f);

	// --- ARENA FLOOR: Very dark charcoal (almost black) ---
	FLinearColor DarkCharcoal(0.03f, 0.03f, 0.04f, 1.0f);
	CreateColorMaterial(Floor, DarkCharcoal, 0.0f, 0.85f);

	// --- PLAYING PLATFORM: Championship royal blue carpet ---
	FLinearColor PlatformBlue(0.0f, 0.10f, 0.40f, 1.0f);
	CreateColorMaterial(PlayingPlatform, PlatformBlue, 0.0f, 0.6f);

	// --- FLOOR LINES: White boundary markings ---
	FLinearColor FloorLineWhite(0.80f, 0.80f, 0.78f, 1.0f);
	CreateColorMaterial(FloorLine1, FloorLineWhite, 0.0f, 0.4f);
	CreateColorMaterial(FloorLine2, FloorLineWhite, 0.0f, 0.4f);
	CreateColorMaterial(FloorLine3, FloorLineWhite, 0.0f, 0.4f);
	CreateColorMaterial(FloorLine4, FloorLineWhite, 0.0f, 0.4f);

	// --- BACKDROP CURTAIN WALLS: Deep navy blue (WTT championship) ---
	FLinearColor ChampBlue(0.01f, 0.03f, 0.14f, 1.0f);
	CreateColorMaterial(BackWall,  ChampBlue, 0.0f, 0.9f);
	CreateColorMaterial(FrontWall, ChampBlue, 0.0f, 0.9f);
	CreateColorMaterial(LeftWall,  ChampBlue, 0.0f, 0.9f);
	CreateColorMaterial(RightWall, ChampBlue, 0.0f, 0.9f);

	// --- OUTER BUILDING WALLS: Very dark concrete ---
	FLinearColor OuterWallColor(0.06f, 0.06f, 0.08f, 1.0f);
	CreateColorMaterial(OuterWallLeft,  OuterWallColor, 0.0f, 0.9f);
	CreateColorMaterial(OuterWallRight, OuterWallColor, 0.0f, 0.9f);
	CreateColorMaterial(OuterWallBack,  OuterWallColor, 0.0f, 0.9f);
	CreateColorMaterial(OuterWallFront, OuterWallColor, 0.0f, 0.9f);

	// --- CEILING: Almost black ---
	CreateColorMaterial(Ceiling, FLinearColor(0.02f, 0.02f, 0.03f, 1.0f), 0.0f, 0.95f);

	// --- GANTRY: Matte black steel ---
	FLinearColor GantryBlack(0.05f, 0.05f, 0.06f, 1.0f);
	CreateColorMaterial(LightGantry, GantryBlack, 0.6f, 0.45f);
	CreateColorMaterial(GantryArm1,  GantryBlack, 0.6f, 0.45f);
	CreateColorMaterial(GantryArm2,  GantryBlack, 0.6f, 0.45f);

	// --- LED RIM STRIPS: Emissive cyan/blue (ceiling edge) ---
	FLinearColor LEDCyan(0.05f, 0.7f, 1.0f, 1.0f);
	CreateEmissiveMaterial(LEDRimLeft,  LEDCyan, 10.f);
	CreateEmissiveMaterial(LEDRimRight, LEDCyan, 10.f);
	FLinearColor LEDBlue(0.1f, 0.4f, 1.0f, 1.0f);
	CreateEmissiveMaterial(LEDRimFront, LEDBlue, 8.f);
	CreateEmissiveMaterial(LEDRimBack,  LEDBlue, 8.f);

	// --- CHAMPIONSHIP BARRIER BOARDS: Vibrant ITTF blue ---
	// (The bright blue boards you see at every professional tournament)
	FLinearColor BarrierBlue(0.0f, 0.22f, 0.80f, 1.0f);
	CreateColorMaterial(BarrierLeft,  BarrierBlue, 0.0f, 0.4f);
	CreateColorMaterial(BarrierRight, BarrierBlue, 0.0f, 0.4f);
	CreateColorMaterial(BarrierFront, BarrierBlue, 0.0f, 0.4f);
	CreateColorMaterial(BarrierBack,  BarrierBlue, 0.0f, 0.4f);

	// --- SCOREBOARDS: Emissive LED blue-green ---
	FLinearColor ScoreGreen(0.0f, 0.8f, 0.4f, 1.0f);
	CreateEmissiveMaterial(ScoreboardLeft,  ScoreGreen, 4.f);
	CreateEmissiveMaterial(ScoreboardRight, ScoreGreen, 4.f);

	// Main overhead scoreboard: bright white/blue glow
	FLinearColor ScoreWhiteBlue(0.3f, 0.6f, 1.0f, 1.0f);
	CreateEmissiveMaterial(MainScoreboardPanel, ScoreWhiteBlue, 6.f);

	// --- SPONSOR BOARDS ---
	FLinearColor SponsorRed(0.6f, 0.05f, 0.05f, 1.0f);
	FLinearColor SponsorGold(0.65f, 0.5f, 0.0f, 1.0f);
	FLinearColor SponsorNavy(0.02f, 0.06f, 0.3f, 1.0f);
	FLinearColor SponsorWhite(0.8f, 0.8f, 0.8f, 1.0f);
	CreateColorMaterial(SponsorBack1,  SponsorRed,   0.0f, 0.35f);
	CreateColorMaterial(SponsorBack2,  SponsorGold,  0.05f, 0.3f);
	CreateColorMaterial(SponsorFront1, SponsorNavy,  0.0f, 0.35f);
	CreateColorMaterial(SponsorFront2, SponsorWhite, 0.0f, 0.4f);

	// --- SPECTATOR SEATING: Dark steel-blue bleachers ---
	FLinearColor SeatingColor(0.06f, 0.09f, 0.18f, 1.0f);
	CreateColorMaterial(SeatingLeft,  SeatingColor, 0.2f, 0.65f);
	CreateColorMaterial(SeatingRight, SeatingColor, 0.2f, 0.65f);
}
