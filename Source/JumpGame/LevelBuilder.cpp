#include "LevelBuilder.h"
#include "Engine/World.h"
#include "Engine/StaticMeshActor.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "Obstacle.h"
#include "KillZone.h"
#include "LevelGoal.h"
#include "Kismet/GameplayStatics.h"

namespace
{
	UStaticMesh* GetCubeMesh()
	{
		return LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
	}
}

FVector ULevelBuilder::BuildLevel(UWorld* World, int32 LevelNumber, TArray<AActor*>& OutSpawned)
{
	if (!World) return FVector::ZeroVector;

	switch (LevelNumber)
	{
		case 1: return BuildLevel1(World, OutSpawned);
		case 2: return BuildLevel2(World, OutSpawned);
		case 3: return BuildLevel3(World, OutSpawned);
		case 4: return BuildLevel4(World, OutSpawned);
		case 5: return BuildLevel5(World, OutSpawned);
		default: return BuildLevel1(World, OutSpawned);
	}
}

AActor* ULevelBuilder::SpawnPlatform(UWorld* World, FVector Location, FVector Scale)
{
	if (!World) return nullptr;

	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	AStaticMeshActor* Platform = World->SpawnActor<AStaticMeshActor>(Location, FRotator::ZeroRotator, Params);
	if (!Platform) return nullptr;

	Platform->SetMobility(EComponentMobility::Movable);
	if (UStaticMeshComponent* Comp = Platform->GetStaticMeshComponent())
	{
		Comp->SetMobility(EComponentMobility::Movable);
		if (UStaticMesh* Cube = GetCubeMesh())
		{
			Comp->SetStaticMesh(Cube);
		}
		Comp->SetWorldScale3D(Scale);
		Comp->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
		Comp->SetCollisionObjectType(ECC_WorldStatic);
		Comp->SetCollisionResponseToAllChannels(ECR_Block);
	}
	return Platform;
}

AActor* ULevelBuilder::SpawnObstacle(UWorld* World, FVector Location, FVector Scale, bool bMoves, FVector MoveOffset, float Speed)
{
	if (!World) return nullptr;

	FTransform SpawnXform(FRotator::ZeroRotator, Location, FVector::OneVector);
	AObstacle* Obs = World->SpawnActorDeferred<AObstacle>(AObstacle::StaticClass(), SpawnXform);
	if (!Obs) return nullptr;

	Obs->bMoves = bMoves;
	Obs->StartLocation = Location;
	Obs->EndLocation = Location + MoveOffset;
	Obs->MoveSpeed = Speed;

	UGameplayStatics::FinishSpawningActor(Obs, SpawnXform);

	if (Obs->Mesh)
	{
		Obs->Mesh->SetWorldScale3D(Scale);
	}

	return Obs;
}

AActor* ULevelBuilder::SpawnKillZone(UWorld* World, FVector Location, FVector Extent)
{
	if (!World) return nullptr;

	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	AKillZone* Kill = World->SpawnActor<AKillZone>(Location, FRotator::ZeroRotator, Params);
	if (Kill && Kill->Trigger)
	{
		Kill->Trigger->SetBoxExtent(Extent);
	}
	return Kill;
}

AActor* ULevelBuilder::SpawnGoal(UWorld* World, FVector Location)
{
	if (!World) return nullptr;

	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	return World->SpawnActor<ALevelGoal>(Location, FRotator::ZeroRotator, Params);
}

FVector ULevelBuilder::BuildLevel1(UWorld* World, TArray<AActor*>& Out)
{
	// Tutorial: 3 simple gaps
	Out.Add(SpawnPlatform(World, FVector(0.f, 0.f, 0.f), FVector(10.f, 6.f, 0.5f)));
	Out.Add(SpawnPlatform(World, FVector(800.f, 0.f, 0.f), FVector(5.f, 5.f, 0.5f)));
	Out.Add(SpawnPlatform(World, FVector(1500.f, 0.f, 0.f), FVector(5.f, 5.f, 0.5f)));
	Out.Add(SpawnPlatform(World, FVector(2200.f, 0.f, 0.f), FVector(8.f, 6.f, 0.5f)));

	Out.Add(SpawnKillZone(World, FVector(1100.f, 0.f, -500.f), FVector(5000.f, 5000.f, 100.f)));

	Out.Add(SpawnGoal(World, FVector(2350.f, 0.f, 200.f)));

	return FVector(-200.f, 0.f, 200.f);
}

FVector ULevelBuilder::BuildLevel2(UWorld* World, TArray<AActor*>& Out)
{
	// Static obstacles to jump over
	Out.Add(SpawnPlatform(World, FVector(1250.f, 0.f, 0.f), FVector(35.f, 6.f, 0.5f)));

	Out.Add(SpawnObstacle(World, FVector(500.f, 0.f, 80.f), FVector(0.5f, 5.f, 1.5f)));
	Out.Add(SpawnObstacle(World, FVector(1100.f, 0.f, 80.f), FVector(0.5f, 5.f, 1.8f)));
	Out.Add(SpawnObstacle(World, FVector(1700.f, 0.f, 80.f), FVector(0.5f, 5.f, 2.2f)));
	Out.Add(SpawnObstacle(World, FVector(2300.f, 0.f, 80.f), FVector(0.5f, 5.f, 2.5f)));

	Out.Add(SpawnKillZone(World, FVector(1200.f, 0.f, -500.f), FVector(5000.f, 5000.f, 100.f)));

	Out.Add(SpawnGoal(World, FVector(2700.f, 0.f, 200.f)));

	return FVector(-200.f, 0.f, 200.f);
}

FVector ULevelBuilder::BuildLevel3(UWorld* World, TArray<AActor*>& Out)
{
	// Moving platforms over a gap
	Out.Add(SpawnPlatform(World, FVector(0.f, 0.f, 0.f), FVector(8.f, 6.f, 0.5f)));

	Out.Add(SpawnObstacle(World, FVector(700.f, -200.f, -50.f), FVector(3.f, 3.f, 0.4f), true, FVector(0.f, 400.f, 0.f), 250.f));
	Out.Add(SpawnObstacle(World, FVector(1400.f, 200.f, -50.f), FVector(3.f, 3.f, 0.4f), true, FVector(0.f, -400.f, 0.f), 300.f));
	Out.Add(SpawnObstacle(World, FVector(2100.f, -200.f, -50.f), FVector(3.f, 3.f, 0.4f), true, FVector(0.f, 400.f, 0.f), 350.f));

	Out.Add(SpawnPlatform(World, FVector(2800.f, 0.f, 0.f), FVector(8.f, 6.f, 0.5f)));

	Out.Add(SpawnKillZone(World, FVector(1400.f, 0.f, -800.f), FVector(5000.f, 5000.f, 100.f)));

	Out.Add(SpawnGoal(World, FVector(2950.f, 0.f, 200.f)));

	return FVector(-200.f, 0.f, 200.f);
}

FVector ULevelBuilder::BuildLevel4(UWorld* World, TArray<AActor*>& Out)
{
	// Vertical climb (zigzag platforms)
	Out.Add(SpawnPlatform(World, FVector(0.f, 0.f, 0.f), FVector(8.f, 6.f, 0.5f)));

	Out.Add(SpawnPlatform(World, FVector(550.f, 0.f, 200.f), FVector(3.f, 3.f, 0.4f)));
	Out.Add(SpawnPlatform(World, FVector(1100.f, 0.f, 400.f), FVector(3.f, 3.f, 0.4f)));
	Out.Add(SpawnPlatform(World, FVector(550.f, 0.f, 600.f), FVector(3.f, 3.f, 0.4f)));
	Out.Add(SpawnPlatform(World, FVector(1100.f, 0.f, 800.f), FVector(3.f, 3.f, 0.4f)));
	Out.Add(SpawnPlatform(World, FVector(550.f, 0.f, 1000.f), FVector(3.f, 3.f, 0.4f)));
	Out.Add(SpawnPlatform(World, FVector(1100.f, 0.f, 1200.f), FVector(8.f, 6.f, 0.5f)));

	Out.Add(SpawnKillZone(World, FVector(550.f, 0.f, -500.f), FVector(5000.f, 5000.f, 100.f)));

	Out.Add(SpawnGoal(World, FVector(1100.f, 0.f, 1400.f)));

	return FVector(-200.f, 0.f, 200.f);
}

FVector ULevelBuilder::BuildLevel5(UWorld* World, TArray<AActor*>& Out)
{
	// Combination — hurdles + moving + ascending
	Out.Add(SpawnPlatform(World, FVector(0.f, 0.f, 0.f), FVector(8.f, 6.f, 0.5f)));

	// hurdle
	Out.Add(SpawnObstacle(World, FVector(450.f, 0.f, 80.f), FVector(0.5f, 5.f, 2.0f)));

	// moving platform
	Out.Add(SpawnObstacle(World, FVector(1000.f, -250.f, -50.f), FVector(3.f, 3.f, 0.4f), true, FVector(0.f, 500.f, 0.f), 300.f));

	// mid platform
	Out.Add(SpawnPlatform(World, FVector(1700.f, 0.f, 0.f), FVector(4.f, 6.f, 0.5f)));

	// moving wall back-and-forth (player must time it)
	Out.Add(SpawnObstacle(World, FVector(2200.f, -200.f, 100.f), FVector(0.5f, 5.f, 2.0f), true, FVector(0.f, 400.f, 0.f), 400.f));

	// ascending platforms
	Out.Add(SpawnPlatform(World, FVector(2700.f, 0.f, 200.f), FVector(3.f, 3.f, 0.4f)));
	Out.Add(SpawnPlatform(World, FVector(3200.f, 0.f, 450.f), FVector(3.f, 3.f, 0.4f)));

	// moving up-down platform
	Out.Add(SpawnObstacle(World, FVector(3700.f, 0.f, 600.f), FVector(3.f, 3.f, 0.4f), true, FVector(0.f, 0.f, 300.f), 250.f));

	// final platform with goal
	Out.Add(SpawnPlatform(World, FVector(4200.f, 0.f, 900.f), FVector(8.f, 6.f, 0.5f)));

	Out.Add(SpawnKillZone(World, FVector(2100.f, 0.f, -600.f), FVector(6000.f, 5000.f, 100.f)));

	Out.Add(SpawnGoal(World, FVector(4350.f, 0.f, 1100.f)));

	return FVector(-200.f, 0.f, 200.f);
}
