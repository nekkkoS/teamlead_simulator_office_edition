// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "StillEarlyContextMenu.generated.h"

class UTextBlock;
class UButton;
class UImage;
class UCanvasPanel;
/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UStillEarlyContextMenu : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;

	//---------------------- Обработчики кликов ----------------------

private:

	UFUNCTION()
	void MainBtnClicked();

	UFUNCTION()
	void HandleBackgroundBtnClickedFromHUD();

	//---------------------- Вёрстка ----------------------

	UPROPERTY(meta = (BindWidget))
	UButton* MainBtn;
};
