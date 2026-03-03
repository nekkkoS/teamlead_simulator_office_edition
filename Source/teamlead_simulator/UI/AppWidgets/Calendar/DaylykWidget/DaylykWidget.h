// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DaylykWidget.generated.h"

class UActionFinishedWidget;
class UDaylykFinishedWidget;
class USizeBox;
enum class EProgrammerSkillName : uint8;
class UTaskManager;
class UTeamLeadSubsystem;
class UTeammate;
class UDaylykTaskRowWidget;
class UTask;
class UTeammateManager;
class UButton;
class UTextBlock;
class UImage;
/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UDaylykWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	explicit UDaylykWidget(const FObjectInitializer& ObjectInitializer);
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

private:
	UFUNCTION()
	void ContinueBtnClicked();
	
	UFUNCTION()
	void Task1Selected();

	UFUNCTION()
	void Task2Selected();

	UFUNCTION()
	void Task3Selected();

	UFUNCTION()
	void Task4Selected();

	UFUNCTION()
	void Task5Selected();

	UPROPERTY()
	UTaskManager* TaskManager;

	UPROPERTY()
	TArray<UTask*> BackLogNewTasks = {};

	UPROPERTY()
	TArray<UTeammate*> Teammates = {};

	UPROPERTY()
	UTeammate* CurrentTeammate = nullptr;

	UPROPERTY()
	UTeamLeadSubsystem* TeamLead;

	void ShowProgrammerReport(int32 ProgrammerIndex);

	void SetProgrammerInfo(UTexture2D* Avatar, const FString& Name, const TArray<EProgrammerSkillName>& Skills,
		const bool IsTeamLead = false);

	int32 CurrentProgrammerIndex = 0;

	bool IsCurrentProgrammerTeamLead = false;

	void SetRandomWorkOnTaskText(const FString& TaskName) const;

	void SetRandomTaskCompletedForTeammate() const;

	void SetRandomTaskCompletedForTeamLead() const;

	UPROPERTY()
	TSubclassOf<UActionFinishedWidget> ActionFinishedWidgetClass;

	void ShowActionFinishedWidget() const;

	
	//---------------------- Вёрстка ----------------------

private:
	UPROPERTY(meta = (BindWidget))
	UImage* ProgrammerAvatarImg;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* ProgrammerNameText;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* ProgrammerSkillsText;

	UPROPERTY(meta = (BindWidget))
	USizeBox* ChooseTaskSizeBox;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* TaskCompletedText;

	UPROPERTY(meta = (BindWidget))
	UDaylykTaskRowWidget* WBP_DaylykTaskRow1;

	UPROPERTY(meta = (BindWidget))
	UDaylykTaskRowWidget* WBP_DaylykTaskRow2;

	UPROPERTY(meta = (BindWidget))
	UDaylykTaskRowWidget* WBP_DaylykTaskRow3;

	UPROPERTY(meta = (BindWidget))
	UDaylykTaskRowWidget* WBP_DaylykTaskRow4;

	UPROPERTY(meta = (BindWidget))
	UDaylykTaskRowWidget* WBP_DaylykTaskRow5;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* WorkOnTaskText;

	UPROPERTY(meta = (BindWidget))
	UButton* ContinueBtn;
};
