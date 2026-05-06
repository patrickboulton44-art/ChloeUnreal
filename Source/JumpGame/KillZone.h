#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "KillZone.generated.h"

UCLASS()
class JUMPGAME_API AKillZone : public AActor
{
	GENERATED_BODY()

public:
	AKillZone();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "KillZone")
	class UBoxComponent* Trigger;

protected:
	UFUNCTION()
	void OnOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
};
