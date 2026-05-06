#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "JumpHUD.generated.h"

UCLASS()
class JUMPGAME_API AJumpHUD : public AHUD
{
	GENERATED_BODY()

public:
	virtual void DrawHUD() override;
};
