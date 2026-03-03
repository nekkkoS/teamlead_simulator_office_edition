// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RowWidget.generated.h"

class UWaitingForReviewContextMenu;
class UTransferredToQAContextMenu;
class UTaskHasNotYetTakenUpContextMenu;
class UTaskDeployedContextMenu;
class UTakeItToWorkContextMenu;
class UProgrammerIsWorkingOnThisTaskContextMenu;
class UGoToCodeEditorContextMenu;
class UTask;
class UImage;
class UBorder;
class UCanvasPanel;
class UButton;
class UHorizontalBox;
class USizeBox;
class UTextBlock;

USTRUCT(BlueprintType)
struct FRowData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString Title;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString Status;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString Assignee;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString Estimate;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString TimeSpent;
};

/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API URowWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void AssigneeTask(UTask* Task) { TaskForThisWidget = Task; }

protected:
	explicit URowWidget(const FObjectInitializer& ObjectInitializer);
	virtual void NativeConstruct() override;

public:

	void SetData(const FRowData& InData);

	void SetTitleText(const FString& NewText) const;

	void SetStatusText(const FString& NewText) const;

	void SetAssigneeText(const FString& NewText) const;

	void SetEstimateText(const FString& NewText) const;

	void SetTimeSpentText(const FString& NewText) const;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (ExposeOnSpawn = "true"))
	FRowData RowData;

private:

	UFUNCTION()
	void MainBtnClicked();

	UPROPERTY()
	UTask* TaskForThisWidget = nullptr;

	UPROPERTY()
	TSubclassOf<UGoToCodeEditorContextMenu> GoToCodeEditorContextMenuClass;

	UPROPERTY()
	TSubclassOf<UProgrammerIsWorkingOnThisTaskContextMenu> ProgrammerIsWorkingOnThisTaskContextMenuClass;

	UPROPERTY()
	TSubclassOf<UTakeItToWorkContextMenu> TakeItToWorkContextMenuClass;

	UPROPERTY()
	TSubclassOf<UTaskDeployedContextMenu> TaskDeployedContextMenuClass;

	UPROPERTY()
	TSubclassOf<UTaskHasNotYetTakenUpContextMenu> TaskHasNotYetTakenUpContextMenuClass;

	UPROPERTY()
	TSubclassOf<UTransferredToQAContextMenu> TransferredToQAContextMenuClass;

	UPROPERTY()
	TSubclassOf<UWaitingForReviewContextMenu> WaitingForReviewContextMenuClass;

	
	//---------------------- Вёрстка ----------------------

protected:
	UPROPERTY(meta = (BindWidget), BlueprintReadOnly)
	UButton* MainBtn;
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* TitleText;

	UPROPERTY(meta = (BindWidget))
	UImage* StatusImage;
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* StatusText;
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* AssigneeText;
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* EstimateText;
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* TimeSpentText;
};
