// Fill out your copyright notice in the Description page of Project Settings.


#include "ChatInboxCardWidget.h"

#include "Components/Button.h"
#include "Components/Overlay.h"
#include "Components/TextBlock.h"

void UChatInboxCardWidget::SetChatPartnerName(const FText& InName) const
{
	ChatPartnerNameText->SetText(InName);
}

void UChatInboxCardWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	MainButton->OnClicked.AddDynamic(this, &UChatInboxCardWidget::HandleMainButtonClicked);
	SetUnreadMessagesCounter(UnreadMessagesCounter);
}

void UChatInboxCardWidget::HandleMainButtonClicked()
{
	OnChatInboxCardClicked.Broadcast();
}

void UChatInboxCardWidget::SetUnreadMessagesCounter(int32 NewValue)
{
	if (UnreadMessagesCounter == NewValue)
		return;

	UnreadMessagesCounter = NewValue;
	UnreadMessagesCounterText->SetText(FText::AsNumber(UnreadMessagesCounter));
	
	const ESlateVisibility NewVisibility = (UnreadMessagesCounter > 0)
		? ESlateVisibility::Visible
		: ESlateVisibility::Hidden;

	UnreadMessagesOverlay->SetVisibility(NewVisibility);
}
