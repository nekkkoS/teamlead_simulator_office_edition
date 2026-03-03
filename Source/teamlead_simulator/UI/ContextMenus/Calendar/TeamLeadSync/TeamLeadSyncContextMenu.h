// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TeamLeadSyncContextMenu.generated.h"

class UActionFinishedWidget;
class UTextBlock;
class UButton;
class UImage;
class UCanvasPanel;
/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UTeamLeadSyncContextMenu : public UUserWidget
{
	GENERATED_BODY()

protected:
	explicit UTeamLeadSyncContextMenu(const FObjectInitializer& ObjectInitializer);
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

private:
	UFUNCTION()
	void ConnectToTeamLeadSyncBtnClicked();

	UFUNCTION()
	void HandleBackgroundBtnClickedFromHUD();

	UPROPERTY()
	TSubclassOf<UActionFinishedWidget> ActionFinishedWidgetClass;

	void ShowActionFinishedWidget();

	//---------------------- Вёрстка ----------------------

	UPROPERTY(meta = (BindWidget))
	UButton* ConnectToTeamLeadSyncBtn;
};
