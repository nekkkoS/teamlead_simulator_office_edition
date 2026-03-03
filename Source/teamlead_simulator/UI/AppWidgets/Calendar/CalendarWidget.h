// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "teamlead_simulator/UI/AppWidgets/AppWidgetBase/AppWidgetBase.h"
#include "CalendarWidget.generated.h"

class UTeamLeadSubsystem;
class UStillEarlyContextMenu;
class UTeamLeadSyncContextMenu;
class UOneOnOneContextMenu;
class ULunchContextMenu;
class UKnowledgeSharingContextMenu;
class UInterviewContextMenu;
class UKnowledgeSharingBtnWgt;
class UTeamLeadSyncBtnWgt;
class UInterviewBtnWgt;
class UOneOnOneBtnWgt;
class ULunchBtnWgt;
class UDaylykContextMenu;
class UDaylykBtnWgt;
class UTimeManager;
class UCurrentTimeMarker;
/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UCalendarWidget : public UAppWidgetBase
{
	GENERATED_BODY()

protected:
	
	explicit UCalendarWidget(const FObjectInitializer& ObjectInitializer);

	virtual void NativeConstruct() override;

	virtual void NativeDestruct() override;

	//---------------------- Реакторы на время ----------------------

private:

	UPROPERTY()
	UTimeManager* TimeSubsystem;

	UFUNCTION()
	void OnTimeChanged();

	UFUNCTION()
	void OnDayOfWeekChanged();

	//---------------------- Обработка нажатий на кнопки ----------------------

	UFUNCTION()
	void OnDailykBtnClicked();

	UFUNCTION()
	void OnInterviewBtnClicked();

	UFUNCTION()
	void OnKnowledgeSharingBtnClicked();

	UFUNCTION()
	void OnLunchBtnClicked();

	UFUNCTION()
	void OnOneOnOneBtnClicked();

	UFUNCTION()
	void OnTeamLeadSyncBtnClicked();

	//---------------------- Классы контекстных менюшек ----------------------

	UPROPERTY()
	TSubclassOf<UDaylykContextMenu> DaylykContextMenuClass;

	UPROPERTY()
	TSubclassOf<UInterviewContextMenu> InterviewContextMenuClass;

	UPROPERTY()
	TSubclassOf<UKnowledgeSharingContextMenu> KnowledgeSharingContextMenuClass;

	UPROPERTY()
	TSubclassOf<ULunchContextMenu> LunchContextMenuClass;

	UPROPERTY()
	TSubclassOf<UOneOnOneContextMenu> OneOnOneContextMenuClass;

	UPROPERTY()
	TSubclassOf<UTeamLeadSyncContextMenu> TeamLeadSyncContextMenuClass;
	
	UPROPERTY()
	TSubclassOf<UStillEarlyContextMenu> StillEarlyContextMenuClass;

	//---------------------- Вёрстка ----------------------

private:

	UPROPERTY(meta = (BindWidget))
	UDaylykBtnWgt* DailykBtnWgt;

	UPROPERTY(meta = (BindWidget))
	UInterviewBtnWgt* InterviewBtnWgt;

	UPROPERTY(meta = (BindWidget))
	UKnowledgeSharingBtnWgt* KnowledgeSharingBtnWgt;

	UPROPERTY(meta = (BindWidget))
	ULunchBtnWgt* LunchBtnWgt;

	UPROPERTY(meta = (BindWidget))
	UOneOnOneBtnWgt* OneOnOneSyncBtnWgt;

	UPROPERTY(meta = (BindWidget))
	UTeamLeadSyncBtnWgt* TeamLeadSyncBtnWgt;
	

	UPROPERTY(meta = (BindWidget))
	UCurrentTimeMarker* TimeMarker10;

	UPROPERTY(meta = (BindWidget))
	UCurrentTimeMarker* TimeMarker11;

	UPROPERTY(meta = (BindWidget))
	UCurrentTimeMarker* TimeMarker12;

	UPROPERTY(meta = (BindWidget))
	UCurrentTimeMarker* TimeMarker13;

	UPROPERTY(meta = (BindWidget))
	UCurrentTimeMarker* TimeMarker14;

	UPROPERTY(meta = (BindWidget))
	UCurrentTimeMarker* TimeMarker15;

	UPROPERTY(meta = (BindWidget))
	UCurrentTimeMarker* TimeMarker16;

	UPROPERTY(meta = (BindWidget))
	UCurrentTimeMarker* TimeMarker17;

	UPROPERTY(meta = (BindWidget))
	UCurrentTimeMarker* TimeMarker18;

	//---------------------- Всякое ----------------------

private:

	void UpdateCurrentTimeMarker();
	
	void UpdateVisibilityInteractiveButtons();
	
	void UpdateInteractiveButtonsDisable() const;

	void TurnOnInteractiveButtonsDisable() const;
	
};
