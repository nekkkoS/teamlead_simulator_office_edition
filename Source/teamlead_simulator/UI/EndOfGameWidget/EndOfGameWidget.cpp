// Fill out your copyright notice in the Description page of Project Settings.


#include "EndOfGameWidget.h"

#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "teamlead_simulator/Core/EndOfGameManager/EndOfGameManager.h"
#include "teamlead_simulator/Core/GameReplaySubsystem/GameReplaySubsystem.h"

void UEndOfGameWidget::NativeConstruct()
{
	Super::NativeConstruct();
	ReplayBtn->OnClicked.AddDynamic(this, &UEndOfGameWidget::OnReplayBtnClicked);
}

void UEndOfGameWidget::NativeDestruct()
{
	ReplayBtn->OnClicked.RemoveDynamic(this, &UEndOfGameWidget::OnReplayBtnClicked);
	Super::NativeDestruct();
}

void UEndOfGameWidget::SetDescriptionText(const FString& InText) const
{
	if (DescriptionText)
	{
		DescriptionText->SetText(FText::FromString(InText));
	}
}

void UEndOfGameWidget::SetDaysBeforeDeadlineText(const int32 DaysBeforeDeadline) const
{
	if (DaysBeforeDeadlineText)
	{
		const int32 AbsDays = FMath::Abs(DaysBeforeDeadline);
		const int32 LastTwoDigits = AbsDays % 100;
		const int32 LastDigit = AbsDays % 10;

		FString DayWord;
		if (LastTwoDigits >= 11 && LastTwoDigits <= 14)
			DayWord = TEXT("дней");
		else if (LastDigit == 1)
			DayWord = TEXT("день");
		else if (LastDigit >= 2 && LastDigit <= 4)
			DayWord = TEXT("дня");
		else
			DayWord = TEXT("дней");

		const FString ResultString = FString::Printf(TEXT("До дедлайна %d %s"), DaysBeforeDeadline, *DayWord);
		DaysBeforeDeadlineText->SetText(FText::FromString(ResultString));
	}
}

void UEndOfGameWidget::SetTasksCompletedText(const int32 Completed, const int32 Total) const
{
	if (TasksCompletedText)
	{
		TasksCompletedText->SetText(
			FText::FromString(FString::Printf(TEXT("Выполнено %d задач из %d"), Completed, Total))
		);
	}
}

void UEndOfGameWidget::SetTipText(const FString& InText) const
{
	if (TipText)
	{
		TipText->SetText(FText::FromString(InText));
	}
}

void UEndOfGameWidget::SetShowTipText(const bool bVisible) const
{
	if (!TipText)
		return;
	
	const ESlateVisibility NewVisibility = bVisible ? ESlateVisibility::Visible : ESlateVisibility::Hidden;
	TipText->SetVisibility(NewVisibility);
}

void UEndOfGameWidget::SetGifImage(EGameOverReason GameOverReason) const
{
	if (!GifImg)
		return;

	UMaterialInterface* Result = nullptr;

	switch (GameOverReason)
	{
	case EGameOverReason::Health:         Result = HealthMaterial; break;
	case EGameOverReason::BurnOut:        Result = BurnoutMaterial; break;
	case EGameOverReason::CompanyStatus:  Result = CompanyStatusMaterial; break;
	case EGameOverReason::Deadline:       Result = DeadlineMaterial; break;
	case EGameOverReason::Win:            Result = WinMaterial; break;
	}

	if (!Result)
		return;

	GifImg->SetBrushFromMaterial(Result);
}

void UEndOfGameWidget::OnReplayBtnClicked()
{
	UGameReplaySubsystem* ReplaySubsystem = GetGameInstance()->GetSubsystem<UGameReplaySubsystem>();
	if (!ReplaySubsystem)
		return;

	ReplaySubsystem->ReplayGame();
}
