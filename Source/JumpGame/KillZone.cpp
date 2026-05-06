#include "KillZone.h"
#include "Components/BoxComponent.h"
#include "JumpCharacter.h"
#include "JumpGameMode.h"
#include "Kismet/GameplayStatics.h"

AKillZone::AKillZone()
{
	PrimaryActorTick.bCanEverTick = false;

	Trigger = CreateDefaultSubobject<UBoxComponent>(TEXT("Trigger"));
	RootComponent = Trigger;
	Trigger->SetBoxExtent(FVector(2500.f, 2500.f, 100.f));
	Trigger->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	Trigger->SetCollisionObjectType(ECC_WorldDynamic);
	Trigger->SetCollisionResponseToAllChannels(ECR_Ignore);
	Trigger->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	Trigger->SetGenerateOverlapEvents(true);
	Trigger->OnComponentBeginOverlap.AddDynamic(this, &AKillZone::OnOverlap);
}

void AKillZone::OnOverlap(UPrimitiveComponent* /*OverlappedComp*/, AActor* OtherActor, UPrimitiveComponent* /*OtherComp*/, int32 /*OtherBodyIndex*/, bool /*bFromSweep*/, const FHitResult& /*SweepResult*/)
{
	if (!OtherActor) return;

	if (Cast<AJumpCharacter>(OtherActor))
	{
		if (AJumpGameMode* GM = Cast<AJumpGameMode>(UGameplayStatics::GetGameMode(this)))
		{
			GM->RespawnPlayer();
		}
	}
}
