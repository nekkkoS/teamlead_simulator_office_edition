// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "OpenCalendarWidget.generated.h"

class UTimeManager;
class UTextBlock;
class UImage;
class UButton;
/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UOpenCalendarWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;


	//------------ Update Reminder visibility ------------

private:
	UFUNCTION()
	void OnTimeChanged();
	void UpdateReminderIndicator();
	void SetReminderVisible(const bool bVisible);

	UPROPERTY()
	UTimeManager* TimeManager;

public:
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
