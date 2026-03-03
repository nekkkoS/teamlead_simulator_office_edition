// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ReviewTeammateWidget.generated.h"

class UActionFinishedWidget;
class UTaskManager;
class UQASubsystem;
class UInboxCardWidget;
class UTask;
class UTimeManager;
class UTeamLeadSubsystem;
class UButton;
/**
 *
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UReviewTeammateWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void Init(UTask* Task, UInboxCardWidget* OwnerInboxCardWidget);

protected:
	explicit UReviewTeammateWidget(const FObjectInitializer& ObjectInitializer);
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	
private:
	
	UFUNCTION()
	void SendToQAWithoutLooking();

	UFUNCTION()
	void LookAtCode();

	UFUNCTION()
	void HandleBackgroundBtnClickedFromHUD();

	UPROPERTY()
	UTeamLeadSubsystem* TeamLead;

	UPROPERTY()
	UTimeManager* TimeManager;

	UPROPERTY()
	UQASubsystem* QASubsystem;

	UPROPERTY()
	UTaskManager* TaskManager;

	UPROPERTY()
	UTask* TaskForThisWidget = nullptr;

	UPROPERTY()
	UInboxCardWidget* OwnerWidget = nullptr;

	UPROPERTY()
	TSubclassOf<UActionFinishedWidget> ActionFinishedWidgetClass;

	void ShowActionFinishedWidgetWithoutLooking() const;
	void ShowActionFinishedTeamLeadFoundBugs() const;
	void ShowActionFinishedTeamLeadApproved() const;
	

	//---------------------- Вёрстка ----------------------
private:
	UPROPERTY(meta = (BindWidget))
	UButton* SendToQAWithoutLookingBtn;

	UPROPERTY(meta = (BindWidget))
	UButton* LookAtCodeBtn;
};
