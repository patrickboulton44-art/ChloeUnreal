#include "JumpHUD.h"
#include "JumpGameMode.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Kismet/GameplayStatics.h"

void AJumpHUD::DrawHUD()
{
	Super::DrawHUD();

	if (!Canvas) return;

	AJumpGameMode* GM = Cast<AJumpGameMode>(UGameplayStatics::GetGameMode(this));
	if (!GM) return;

	if (GM->bGameComplete)
	{
		const FString WinText = TEXT("ALL 5 LEVELS COMPLETE!");
		FCanvasTextItem WinItem(
			FVector2D(Canvas->SizeX * 0.5f - 280.f, Canvas->SizeY * 0.5f - 30.f),
			FText::FromString(WinText),
			GEngine->GetLargeFont(),
			FLinearColor(1.f, 0.85f, 0.2f));
		WinItem.Scale = FVector2D(3.0f, 3.0f);
		WinItem.EnableShadow(FLinearColor::Black);
		Canvas->DrawItem(WinItem);
		return;
	}

	const FString LevelText = FString::Printf(TEXT("Level %d / 5"), GM->CurrentLevel);
	FCanvasTextItem LevelItem(
		FVector2D(40.f, 30.f),
		FText::FromString(LevelText),
		GEngine->GetLargeFont(),
		FLinearColor::White);
	LevelItem.Scale = FVector2D(2.5f, 2.5f);
	LevelItem.EnableShadow(FLinearColor::Black);
	Canvas->DrawItem(LevelItem);

	const FString HintText = TEXT("WASD = move    SPACE = jump (double-jump)    Reach the spinning pillar");
	FCanvasTextItem HintItem(
		FVector2D(40.f, 90.f),
		FText::FromString(HintText),
		GEngine->GetMediumFont(),
		FLinearColor(0.85f, 0.85f, 0.85f));
	HintItem.EnableShadow(FLinearColor::Black);
	Canvas->DrawItem(HintItem);
}
