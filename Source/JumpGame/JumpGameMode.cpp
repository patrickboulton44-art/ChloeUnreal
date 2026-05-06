#include "JumpGameMode.h"
#include "JumpCharacter.h"
#include "JumpHUD.h"
#include "LevelBuilder.h"
#include "Engine/World.h"
#include "Engine/DirectionalLight.h"
#include "Engine/SkyLight.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/SkyLightComponent.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

AJumpGameMode::AJumpGameMode()
{
	DefaultPawnClass = AJumpCharacter::StaticClass();
	HUDClass = AJumpHUD::StaticClass();
}

void AJumpGameMode::BeginPlay()
{
	Super::BeginPlay();

	SetupLighting();

	Builder = NewObject<ULevelBuilder>(this);

	LoadLevel(1);
}

void AJumpGameMode::SetupLighting()
{
	if (bLightingSetup) return;
	bLightingSetup = true;

	UWorld* World = GetWorld();
	if (!World) return;

	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	ADirectionalLight* Sun = World->SpawnActor<ADirectionalLight>(
		FVector(0.f, 0.f, 1000.f),
		FRotator(-50.f, 30.f, 0.f),
		Params);
	if (Sun && Sun->GetLightComponent())
	{
		Sun->GetLightComponent()->SetMobility(EComponentMobility::Movable);
		Sun->GetLightComponent()->SetIntensity(8.f);
		Sun->GetLightComponent()->SetLightColor(FLinearColor(1.f, 0.95f, 0.85f));
	}

	ASkyLight* Sky = World->SpawnActor<ASkyLight>(FVector::ZeroVector, FRotator::ZeroRotator, Params);
	if (Sky && Sky->GetLightComponent())
	{
		Sky->GetLightComponent()->SetMobility(EComponentMobility::Movable);
		Sky->GetLightComponent()->SetIntensity(1.5f);
		Sky->GetLightComponent()->SetLightColor(FLinearColor(0.6f, 0.7f, 0.95f));
		Sky->GetLightComponent()->bRealTimeCapture = true;
	}
}

void AJumpGameMode::ClearLevel()
{
	for (AActor* A : SpawnedActors)
	{
		if (IsValid(A))
		{
			A->Destroy();
		}
	}
	SpawnedActors.Empty();
}

void AJumpGameMode::LoadLevel(int32 LevelNumber)
{
	ClearLevel();
	CurrentLevel = FMath::Clamp(LevelNumber, 1, 5);
	bGameComplete = false;

	if (Builder)
	{
		PlayerStartLocation = Builder->BuildLevel(GetWorld(), CurrentLevel, SpawnedActors);
	}

	if (UWorld* World = GetWorld())
	{
		FTimerHandle Handle;
		World->GetTimerManager().SetTimer(Handle, this, &AJumpGameMode::RespawnPlayer, 0.05f, false);
	}
	else
	{
		RespawnPlayer();
	}
}

void AJumpGameMode::RespawnPlayer()
{
	APawn* Pawn = UGameplayStatics::GetPlayerPawn(this, 0);
	if (AJumpCharacter* Char = Cast<AJumpCharacter>(Pawn))
	{
		Char->RespawnAt(PlayerStartLocation);
	}
}

void AJumpGameMode::AdvanceLevel()
{
	if (CurrentLevel >= 5)
	{
		bGameComplete = true;
		if (UWorld* World = GetWorld())
		{
			FTimerHandle Handle;
			FTimerDelegate Del = FTimerDelegate::CreateWeakLambda(this, [this]()
			{
				bGameComplete = false;
				LoadLevel(1);
			});
			World->GetTimerManager().SetTimer(Handle, Del, 3.f, false);
		}
	}
	else
	{
		LoadLevel(CurrentLevel + 1);
	}
}
