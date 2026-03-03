// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "OpenTaskManagerWidget.generated.h"

class UTextBlock;
class UImage;
class UTaskManager;
class UTimeManager;
class UButton;
/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UOpenTaskManagerWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void SetReminderVisible(const bool bVisible);
	
	UPROPERTY(meta = (BindWidget))
	UButton* MainBtn;

private:
	UPROPERTY(meta = (BindWidget))
	UImage* ReminderBgImage;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* ReminderText;

	UPROPERTY(Transient, meta = (BindWidgetAnim))
	UWidgetAnimation* ScaleAnim;
};
