// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WeekendReminderWidget.generated.h"

class UTimeManager;
class UButton;
class UTextBlock;
class UImage;
/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UWeekendReminderWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

private:

	UFUNCTION()
	void UpdateWeekDayReminderText();

	UFUNCTION()
	void UpdateDeadlineReminderText();

	UFUNCTION()
	void UpdateTasksReminderText();

	UPROPERTY()
	UTimeManager* TimeManager;

	UFUNCTION()
	void OnRestUntilMondayBtnClicked();

	UFUNCTION()
	void OnThinkAgainBtnClicked();

	void BlurOffAndAllowClickOnBackGroundBtn();

	void ShowHUDNewDayReminderAndBlurOn() const;


	//---------------------- Вёрстка ----------------------

private:
	UPROPERTY(meta = (BindWidget))
	UTextBlock* WeekDayReminderText;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* DeadlineReminderText;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* TasksReminderText;

	UPROPERTY(meta = (BindWidget))
	UButton* RestUntilMondayBtn;

	UPROPERTY(meta = (BindWidget))
	UButton* ThinkAgainBtn;
};
