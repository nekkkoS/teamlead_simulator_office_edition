// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WorkDayReminderWidget.generated.h"

class UButton;
class UTimeManager;
class UTextBlock;
class UImage;
/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UWorkDayReminderWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

private:
	UFUNCTION()
	void OnCloseBtnClicked();

	void BlurOffAndUnlockClickOnBackGroundBtn() const;

	UFUNCTION()
	void UpdateWeekDayReminderText();

	UFUNCTION()
	void UpdateDeadlineReminderText();

	UFUNCTION()
	void UpdateTasksReminderText();

	UPROPERTY()
	UTimeManager* TimeManager;

	
	//---------------------- Вёрстка ----------------------

private:
	UPROPERTY(meta = (BindWidget))
	UTextBlock* WeekDayReminderText;

	UPROPERTY(meta = (BindWidget))
	UButton* CloseBtn;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* DeadlineReminderText;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* TasksReminderText;
};
