// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "KnowledgeSharingContextMenu.generated.h"

class UActionFinishedWidget;
class UTeamLeadSubsystem;
class UTextBlock;
class UButton;
class UImage;
class UCanvasPanel;
/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UKnowledgeSharingContextMenu : public UUserWidget
{
	GENERATED_BODY()

protected:
	explicit UKnowledgeSharingContextMenu(const FObjectInitializer& ObjectInitializer);
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

private:
	UFUNCTION()
	void ConnectToKnowledgeSharingBtnClicked();

	UFUNCTION()
	void HandleBackgroundBtnClickedFromHUD();

	UPROPERTY()
	TSubclassOf<UActionFinishedWidget> ActionFinishedWidgetClass;

	void ShowActionFinishedWidget() const;
	

	//---------------------- Вёрстка ----------------------

private:

	UPROPERTY(meta = (BindWidget))
	UButton* ConnectToKnowledgeSharingBtn;
};
