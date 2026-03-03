// Fill out your copyright notice in the Description page of Project Settings.


#include "OpenTaskManagerWidget.h"

#include "Components/Image.h"
#include "Components/TextBlock.h"

void UOpenTaskManagerWidget::SetReminderVisible(const bool bVisible)
{
	if (bVisible)
	{
		ReminderBgImage->SetVisibility(ESlateVisibility::Visible);
		ReminderText->SetVisibility(ESlateVisibility::Visible);
		if (!IsAnimationPlaying(ScaleAnim))
			PlayAnimation(ScaleAnim, 0.4f, 0);
	}
	else
	{
		ReminderBgImage->SetVisibility(ESlateVisibility::Hidden);
		ReminderText->SetVisibility(ESlateVisibility::Hidden);
		StopAnimation(ScaleAnim);
	}
}
