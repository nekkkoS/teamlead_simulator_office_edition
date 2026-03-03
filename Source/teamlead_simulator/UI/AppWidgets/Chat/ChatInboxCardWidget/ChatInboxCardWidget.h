// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ChatInboxCardWidget.generated.h"

class UOverlay;
class UTextBlock;
class UButton;
class UImage;


DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnChatInboxCardClicked);
/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UChatInboxCardWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintAssignable)
	FOnChatInboxCardClicked OnChatInboxCardClicked;
	void SetChatPartnerName(const FText& InName) const;

protected:
	virtual void NativeConstruct() override;

private:
	UFUNCTION()
	void HandleMainButtonClicked();

	
	//------------ Unread messages counter ------------

public:
	void SetUnreadMessagesCounter(int32 NewValue);
	int32 GetUnreadMessagesCounter() const { return UnreadMessagesCounter; }
	int32 UnreadMessagesCounter = 0;
	

	//------------ Layout ------------

private:
	UPROPERTY(meta = (BindWidget))
	UButton* MainButton;

public:
	UPROPERTY(meta = (BindWidget))
	UImage* OnlineIndicatorImage;

private:
	UPROPERTY(meta = (BindWidget))
	UTextBlock* ChatPartnerNameText;

	UPROPERTY(meta = (BindWidget))
	UOverlay* UnreadMessagesOverlay;

	UPROPERTY(meta = (BindWidget))
	UImage* UnreadMessagesBGImage;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* UnreadMessagesCounterText;
};
