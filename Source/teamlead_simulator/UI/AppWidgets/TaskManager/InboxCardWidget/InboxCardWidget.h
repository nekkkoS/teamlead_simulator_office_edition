// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "InboxCardWidget.generated.h"

class UTimeManager;
class UFixBugsFromProductionWidget;
class UReviewTeammateWidget;
class UTask;
class UCanvasPanel;
class UButton;
class UVerticalBox;
class UTextBlock;
class UBorder;
/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UInboxCardWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void SetTask(UTask* Task);

protected:
	UInboxCardWidget(const FObjectInitializer& ObjectInitializer);
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

private:
	UPROPERTY()
	UTask* TaskForThisWidget = nullptr;

	UFUNCTION()
	void MainBtnClicked();

	UPROPERTY()
	TSubclassOf<UReviewTeammateWidget> ReviewTeammateWidgetClass;

	UPROPERTY()
	TSubclassOf<UFixBugsFromProductionWidget> FixBugsFromProductionClass;

	
	//---------------------- Вёрстка ----------------------
	
protected:
	UPROPERTY(meta = (BindWidget), BlueprintReadOnly)
	UButton* MainButton;

	UPROPERTY(meta = (BindWidget))
	UVerticalBox* MainVerticalBox;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* AuthorNameAndMessageTimeText;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* TaskNameText;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* TaskStatusText;

	UPROPERTY(meta = (BindWidget))
	UBorder* DividingLineBorder;
};
