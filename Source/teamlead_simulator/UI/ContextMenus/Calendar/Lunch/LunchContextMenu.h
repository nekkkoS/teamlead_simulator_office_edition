// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "LunchContextMenu.generated.h"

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
class TEAMLEAD_SIMULATOR_API ULunchContextMenu : public UUserWidget
{
	GENERATED_BODY()

protected:
	explicit ULunchContextMenu(const FObjectInitializer& ObjectInitializer);
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

private:
	UFUNCTION()
	void HaveLunchBtnClicked();

	UFUNCTION()
	void HandleBackgroundBtnClickedFromHUD();

	UPROPERTY()
	TSubclassOf<UActionFinishedWidget> ActionFinishedWidgetClass;

	void ShowActionFinishedWidget() const;
	
	
	//---------------------- Вёрстка ----------------------

private:
	UPROPERTY(meta = (BindWidget))
	UButton* HaveLunchBtn;
};
