// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "OpenChatWidget.generated.h"

class UTextBlock;
class UImage;
class UButton;
/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UOpenChatWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;

public:
	void SetUnreadCount(int32 NewCount);
	void IncrementUnreadCount(int32 Delta);
	int32 GetUnreadCount() const { return AllUnreadMessagesCounter; }
	
	UPROPERTY(meta = (BindWidget))
	UButton* MainBtn;

private:
	UPROPERTY(meta = (BindWidget))
	UImage* UnreadMessagesCounterBgImage;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* AllUnreadMessagesCounterText;

	int32 AllUnreadMessagesCounter = 0;

	UPROPERTY(Transient, meta = (BindWidgetAnim))
	UWidgetAnimation* ScaleAnim;
};
