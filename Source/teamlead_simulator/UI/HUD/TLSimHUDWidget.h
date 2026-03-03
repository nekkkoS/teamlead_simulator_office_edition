// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/CanvasPanel.h"
#include "TLSimHUDWidget.generated.h"

class UChatWidget;
class UStartWidget;
class UFinishJobContextMenu;
class UEndOfGameWidget;
class UWeekendReminderWidget;
class UTimeManager;
class UOpenTaskManagerWidget;
class UTableWidget;
class UOpenCalendarWidget;
class UOpenChatWidget;
class UWorkDayReminderWidget;
class UAppWidgetBase;
class UTeamLeadStatsWidget;
class UTimeWidget;
class UCanvasPanel;
class UImage;
class UHorizontalBox;
class UButton;
class UBackgroundBlur;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnBackgroundBtnClicked);

/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UTLSimHUDWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	explicit UTLSimHUDWidget(const FObjectInitializer& ObjectInitializer);
	virtual void NativeOnInitialized() override;
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

public:
	UFUNCTION()
	void BlurOn();

	UFUNCTION()
	void BlurOff();

	UPROPERTY(BlueprintAssignable)
	FOnBackgroundBtnClicked OnBackgroundBtnClicked;

	// Сокрытие | Смена виджета приложения
	void ToggleWidget(UAppWidgetBase* TargetWidget);

	UTableWidget* GetTaskManagerTasksSectionWidget() const;

	UAppWidgetBase* GetTaskManager() const { return TaskManager; }

	UAppWidgetBase* GetCodeEditor() const { return CodeEditor; }

	
	//---------------------- Блокировка / Разблокировка нажатия на BackGroundBtn ----------------------

public:
	UFUNCTION()
	void BlockClickOnBackGroundBtn() {IsBlockClickOnBackGroundBtn = true;}

	UFUNCTION()
	void UnlockClickOnBackGroundBtn() {IsBlockClickOnBackGroundBtn = false;}

	UFUNCTION(BlueprintCallable)
	bool GetIsBlockClickOnBackGroundBtn() const { return IsBlockClickOnBackGroundBtn; }
	
private:
	bool IsBlockClickOnBackGroundBtn = false;
	

	//---------------------- NewDayReminder ----------------------

public:
	void ShowNewDayReminder();
	void BlockShowNewDayReminder() { IsBlockShowNewDayReminder = true; }
	void UnlockShowNewDayReminder() { IsBlockShowNewDayReminder = false; }

private:
	bool IsBlockShowNewDayReminder = false;


	//---------------------- FinishWorkDayTutorial ----------------------
public:
	void PlayFinishWorkDayTutorial();
	void StopFinishWorkDayTutorial();

	
	//---------------------- Вёрстка ----------------------

private:
	UPROPERTY(meta = (BindWidget))
	UCanvasPanel* MainCanvasPanel;

	UPROPERTY(meta = (BindWidget))
	UImage* BGDayImage;

	UPROPERTY(meta = (BindWidget))
	UImage* BGNightImage;

	UPROPERTY(meta = (BindWidget))
	UImage* TaskBarBGImage;

	UPROPERTY(meta = (BindWidget))
	UHorizontalBox* TaskBarHorizontalBox;

	UPROPERTY(meta = (BindWidget))
	UTimeWidget* HUDTime;

	UPROPERTY(meta = (BindWidget))
	UTeamLeadStatsWidget* HUDPlayerStats;

	UPROPERTY(meta = (BindWidget))
	UAppWidgetBase* TaskManager;

	UPROPERTY(meta = (BindWidget))
	UAppWidgetBase* Calendar;

public:
	UPROPERTY(meta = (BindWidget))
	UChatWidget* Chat;

private:
	UPROPERTY(meta = (BindWidget))
	UAppWidgetBase* CodeEditor;

	UPROPERTY(meta = (BindWidget))
	UAppWidgetBase* Browser;

	UPROPERTY(meta = (BindWidget))
	UAppWidgetBase* Instruction;

public:

	UPROPERTY(meta = (BindWidget))
	UOpenTaskManagerWidget* WBP_OpenTaskManager;

	UPROPERTY(meta = (BindWidget))
	UOpenCalendarWidget* WBP_OpenCalendar;
	
	UPROPERTY(meta = (BindWidget))
	UOpenChatWidget* WBP_OpenChat;

protected:
	UPROPERTY(meta = (BindWidget), BlueprintReadOnly)
	UButton* CodeEditorBtn;

	UPROPERTY(meta = (BindWidget), BlueprintReadOnly)
	UButton* BrowserBtn;

	UPROPERTY(meta = (BindWidget), BlueprintReadOnly)
	UButton* InstructionBtn;

	UPROPERTY(meta = (BindWidget), BlueprintReadOnly)
	UButton* FinishJobBtn;

	UPROPERTY(meta = (BindWidget), BlueprintReadOnly)
	UImage* TutorialArrowImg;

	UPROPERTY(Transient, meta = (BindWidgetAnim))
	UWidgetAnimation* FinishWorkDayTutorialAnim;

	UPROPERTY(meta = (BindWidget))
	UBackgroundBlur* BGBlur;

	UPROPERTY(meta = (BindWidget))
	UButton* BackGroundBtn;

	UPROPERTY(meta = (BindWidget))
	UWorkDayReminderWidget* WorkDayReminder;

	UPROPERTY(meta = (BindWidget))
	UWeekendReminderWidget* WeekendReminder;

public:

	UPROPERTY(meta = (BindWidget))
	UEndOfGameWidget* EndOfGameWidget;

	UPROPERTY(meta = (BindWidget))
	UStartWidget* StartWidget;
	
	//---------------------- Обработчики кликов ----------------------

private:
	UFUNCTION()
	void OnTaskManagerClicked();

	UFUNCTION()
	void OnCalendarClicked();

	UFUNCTION()
	void OnChatClicked();

	UFUNCTION()
	void OnCodeEditorClicked();

	UFUNCTION()
	void OnBrowserClicked();

	UFUNCTION()
	void OnInstructionClicked();

	UFUNCTION()
	void OnBackGroundBtnClicked();


	//---------------------- Кнопка "Завершить работу" ----------------------

	UFUNCTION()
	void OnFinishJobBtnClicked();

	UPROPERTY()
	TSubclassOf<UFinishJobContextMenu> FinishJobContextMenuClass;

	
	//---------------------- Всякое ----------------------
	
private:
	
	UPROPERTY()
	UAppWidgetBase* ActiveAppWidget = nullptr;

	UPROPERTY()
	UTimeManager* TimeManager;

	UFUNCTION()
	void OnTimeChanged();

	void UpdateDayNightVisual() const;
};
