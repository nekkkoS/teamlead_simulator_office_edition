// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "InboxWidget.generated.h"

class UTaskManager;
class UTimeManager;
class UInboxCardWidget;
class UCanvasPanel;
class UImage;
class UScrollBox;

/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UInboxWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	explicit UInboxWidget(const FObjectInitializer& ObjectInitializer);
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

private:

	void UpdateInboxMessagesScrollBox();

	UFUNCTION()
	void OnTimeChanged();

	UPROPERTY()
	UTimeManager* TimeManager;

	UPROPERTY()
	UTaskManager* TaskManager;

	UPROPERTY()
	TSubclassOf<UInboxCardWidget> InboxCardWidgetClass;

	UPROPERTY()
	TArray<UInboxCardWidget*> InboxCardWidgets;

	void SetVisibleTaskManagerWidgetReminder() const;


	//---------------------- Вёрстка ----------------------

private:

	UPROPERTY(meta = (BindWidget))
	UCanvasPanel* MainCanvasPanel;

	UPROPERTY(meta = (BindWidget))
	UImage* BGImage;

	UPROPERTY(meta = (BindWidget))
	UScrollBox* InboxMessagesScrollBox;
};
