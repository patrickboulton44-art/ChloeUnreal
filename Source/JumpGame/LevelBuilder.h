#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "LevelBuilder.generated.h"

UCLASS()
class JUMPGAME_API ULevelBuilder : public UObject
{
	GENERATED_BODY()

public:
	FVector BuildLevel(class UWorld* World, int32 LevelNumber, TArray<AActor*>& OutSpawned);

private:
	AActor* SpawnPlatform(class UWorld* World, FVector Location, FVector Scale);
	AActor* SpawnObstacle(class UWorld* World, FVector Location, FVector Scale, bool bMoves = false, FVector MoveOffset = FVector::ZeroVector, float Speed = 200.f);
	AActor* SpawnKillZone(class UWorld* World, FVector Location, FVector Extent);
	AActor* SpawnGoal(class UWorld* World, FVector Location);

	FVector BuildLevel1(class UWorld* World, TArray<AActor*>& Out);
	FVector BuildLevel2(class UWorld* World, TArray<AActor*>& Out);
	FVector BuildLevel3(class UWorld* World, TArray<AActor*>& Out);
	FVector BuildLevel4(class UWorld* World, TArray<AActor*>& Out);
	FVector BuildLevel5(class UWorld* World, TArray<AActor*>& Out);
};
