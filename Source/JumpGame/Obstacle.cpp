#include "Obstacle.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

AObstacle::AObstacle()
{
	PrimaryActorTick.bCanEverTick = true;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	RootComponent = Mesh;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeMesh.Succeeded())
	{
		Mesh->SetStaticMesh(CubeMesh.Object);
	}

	Mesh->SetMobility(EComponentMobility::Movable);
	Mesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	Mesh->SetCollisionObjectType(ECC_WorldStatic);
	Mesh->SetCollisionResponseToAllChannels(ECR_Block);
}

void AObstacle::BeginPlay()
{
	Super::BeginPlay();

	if (StartLocation.IsZero())
	{
		StartLocation = GetActorLocation();
	}
	if (EndLocation.IsZero())
	{
		EndLocation = StartLocation;
	}
}

void AObstacle::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!bMoves) return;

	const float Distance = FVector::Dist(StartLocation, EndLocation);
	if (Distance < KINDA_SMALL_NUMBER) return;

	TimeAlpha += DeltaTime * Direction * (MoveSpeed / Distance);
	if (TimeAlpha >= 1.f)
	{
		TimeAlpha = 1.f;
		Direction = -1.f;
	}
	else if (TimeAlpha <= 0.f)
	{
		TimeAlpha = 0.f;
		Direction = 1.f;
	}

	const FVector NewLocation = FMath::Lerp(StartLocation, EndLocation, TimeAlpha);
	SetActorLocation(NewLocation, true);
}
