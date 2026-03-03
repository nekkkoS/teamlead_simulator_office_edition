// Fill out your copyright notice in the Description page of Project Settings.


#include "OpenChatWidget.h"

#include "Components/Image.h"
#include "Components/TextBlock.h"

void UOpenChatWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	SetUnreadCount(0);
}

void UOpenChatWidget::SetUnreadCount(int32 NewCount)
{
	AllUnreadMessagesCounter = FMath::Max(NewCount, 0);

	if (AllUnreadMessagesCounter == 0)
	{
		UnreadMessagesCounterBgImage->SetVisibility(ESlateVisibility::Hidden);
		AllUnreadMessagesCounterText->SetVisibility(ESlateVisibility::Hidden);
		StopAnimation(ScaleAnim);
	}
	else
	{
		UnreadMessagesCounterBgImage->SetVisibility(ESlateVisibility::Visible);
		AllUnreadMessagesCounterText->SetVisibility(ESlateVisibility::Visible);
		if (!IsAnimationPlaying(ScaleAnim))
			PlayAnimation(ScaleAnim, 0.6f, 0);
	}

	AllUnreadMessagesCounterText->SetText(FText::AsNumber(AllUnreadMessagesCounter));
}

void UOpenChatWidget::IncrementUnreadCount(int32 Delta)
{
	SetUnreadCount(AllUnreadMessagesCounter + Delta);
}
