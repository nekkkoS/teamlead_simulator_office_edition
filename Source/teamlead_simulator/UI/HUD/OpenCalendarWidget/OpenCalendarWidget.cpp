// Fill out your copyright notice in the Description page of Project Settings.


#include "OpenCalendarWidget.h"

#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "teamlead_simulator/Core/TimeManager/TimeManager.h"

void UOpenCalendarWidget::NativeConstruct()
{
	Super::NativeConstruct();

	
	TimeManager = GetGameInstance()->GetSubsystem<UTimeManager>();
	check(TimeManager != nullptr);
	TimeManager->OnTimeChanged.AddDynamic(this, &UOpenCalendarWidget::OnTimeChanged);
	
	SetReminderVisible(false);
	UpdateReminderIndicator();
}

void UOpenCalendarWidget::NativeDestruct()
{
	if (TimeManager)
		TimeManager->OnTimeChanged.RemoveDynamic(this, &UOpenCalendarWidget::OnTimeChanged);
	
	Super::NativeDestruct();
}

void UOpenCalendarWidget::OnTimeChanged()
{
	UpdateReminderIndicator();
}

void UOpenCalendarWidget::UpdateReminderIndicator()
{
	if (!TimeManager)
		return;

	const int32 CurrentHour = TimeManager->GetCurrentHour();
	const EGameDayOfWeek CurrentDay = TimeManager->GetCurrentDayOfWeek();

	bool bShouldShowReminder = false;

	// Проверки аналогичные в UCalendarWidget
	switch (CurrentDay)
	{
	case EGameDayOfWeek::Monday:
		if (CurrentHour == 10 || CurrentHour == 13 || CurrentHour == 14)
			bShouldShowReminder = true;
		break;

	case EGameDayOfWeek::Tuesday:
		if (CurrentHour == 10 || CurrentHour == 13 || CurrentHour == 14)
			bShouldShowReminder = true;
		break;

	case EGameDayOfWeek::Wednesday:
		if (CurrentHour == 10 || CurrentHour == 13 || CurrentHour == 14 || CurrentHour == 16)
			bShouldShowReminder = true;
		break;

	case EGameDayOfWeek::Thursday:
		if (CurrentHour == 10 || CurrentHour == 13 || CurrentHour == 16)
			bShouldShowReminder = true;
		break;

	case EGameDayOfWeek::Friday:
		if (CurrentHour == 10 || CurrentHour == 13 || CurrentHour == 14)
			bShouldShowReminder = true;
		break;

	case EGameDayOfWeek::Saturday:
	case EGameDayOfWeek::Sunday:
		if (CurrentHour == 13)
			bShouldShowReminder = true;
		break;

	default: break;
	}

	SetReminderVisible(bShouldShowReminder);
}

void UOpenCalendarWidget::SetReminderVisible(const bool bVisible)
{
	if (!ReminderBgImage || !ReminderText || !ScaleAnim)
		return;
	
	if (bVisible)
	{
		ReminderBgImage->SetVisibility(ESlateVisibility::Visible);
		ReminderText->SetVisibility(ESlateVisibility::Visible);
		if (!IsAnimationPlaying(ScaleAnim))
			PlayAnimation(ScaleAnim, 0.2f, 0);
	}
	else
	{
		ReminderBgImage->SetVisibility(ESlateVisibility::Hidden);
		ReminderText->SetVisibility(ESlateVisibility::Hidden);
		StopAnimation(ScaleAnim);
	}
}
