#include "LevelGoal.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "JumpCharacter.h"
#include "JumpGameMode.h"
#include "Kismet/GameplayStatics.h"
#include "UObject/ConstructorHelpers.h"

ALevelGoal::ALevelGoal()
{
	PrimaryActorTick.bCanEverTick = true;

	Trigger = CreateDefaultSubobject<UBoxComponent>(TEXT("Trigger"));
	RootComponent = Trigger;
	Trigger->SetBoxExtent(FVector(120.f, 120.f, 250.f));
	Trigger->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	Trigger->SetCollisionObjectType(ECC_WorldDynamic);
	Trigger->SetCollisionResponseToAllChannels(ECR_Ignore);
	Trigger->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	Trigger->SetGenerateOverlapEvents(true);
	Trigger->OnComponentBeginOverlap.AddDynamic(this, &ALevelGoal::OnOverlap);

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(Trigger);
	Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Mesh->SetMobility(EComponentMobility::Movable);
	Mesh->SetRelativeScale3D(FVector(2.f, 2.f, 5.f));

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderMesh(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	if (CylinderMesh.Succeeded())
	{
		Mesh->SetStaticMesh(CylinderMesh.Object);
	}
}

void ALevelGoal::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (Mesh)
	{
		FRotator Rot = Mesh->GetRelativeRotation();
		Rot.Yaw += DeltaTime * 90.f;
		Mesh->SetRelativeRotation(Rot);
	}
}

void ALevelGoal::OnOverlap(UPrimitiveComponent* /*OverlappedComp*/, AActor* OtherActor, UPrimitiveComponent* /*OtherComp*/, int32 /*OtherBodyIndex*/, bool /*bFromSweep*/, const FHitResult& /*SweepResult*/)
{
	if (bTriggered || !OtherActor) return;

	if (Cast<AJumpCharacter>(OtherActor))
	{
		bTriggered = true;
		if (AJumpGameMode* GM = Cast<AJumpGameMode>(UGameplayStatics::GetGameMode(this)))
		{
			GM->AdvanceLevel();
		}
	}
}
