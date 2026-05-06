#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "JumpGameMode.generated.h"

UCLASS()
class JUMPGAME_API AJumpGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AJumpGameMode();

	virtual void BeginPlay() override;

	UPROPERTY(BlueprintReadOnly, Category = "Game")
	int32 CurrentLevel = 1;

	UPROPERTY(BlueprintReadOnly, Category = "Game")
	FVector PlayerStartLocation = FVector::ZeroVector;

	UPROPERTY(BlueprintReadOnly, Category = "Game")
	bool bGameComplete = false;

	void RespawnPlayer();
	void AdvanceLevel();
	void LoadLevel(int32 LevelNumber);

protected:
	UPROPERTY()
	TArray<AActor*> SpawnedActors;

	UPROPERTY()
	class ULevelBuilder* Builder;

private:
	void ClearLevel();
	void SetupLighting();
	bool bLightingSetup = false;
};
