// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "FinishJobContextMenu.generated.h"

class UTextBlock;
class UButton;
class UCanvasPanel;
/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UFinishJobContextMenu : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	//---------------------- Обработчики кликов ----------------------

private:
	UFUNCTION()
	void MainBtnClicked();

	UFUNCTION()
	void HandleBackgroundBtnClickedFromHUD();

	//---------------------- Помогаторы ----------------------

private:
	void ShowHUDNewDayReminder();
	void FinishCurrentWorkDay() const;

private:
	UPROPERTY(meta = (BindWidget))
	UButton* MainBtn;
};
