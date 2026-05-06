#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "JumpCharacter.generated.h"

UCLASS()
class JUMPGAME_API AJumpCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AJumpCharacter();

	virtual void BeginPlay() override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	class USpringArmComponent* SpringArm;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	class UCameraComponent* Camera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visual")
	class UStaticMeshComponent* VisibleBody;

	void RespawnAt(const FVector& Location);

protected:
	void MoveForward(float Value);
	void MoveRight(float Value);
};
