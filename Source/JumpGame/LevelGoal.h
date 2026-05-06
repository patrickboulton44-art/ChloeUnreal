#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LevelGoal.generated.h"

UCLASS()
class JUMPGAME_API ALevelGoal : public AActor
{
	GENERATED_BODY()

public:
	ALevelGoal();

	virtual void Tick(float DeltaTime) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Goal")
	class UBoxComponent* Trigger;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Goal")
	class UStaticMeshComponent* Mesh;

protected:
	UFUNCTION()
	void OnOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

private:
	bool bTriggered = false;
};
