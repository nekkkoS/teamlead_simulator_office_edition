// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "NothingToChatContextMenu.generated.h"

class UTextBlock;
class UButton;
class UImage;
class UCanvasPanel;
/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UNothingToChatContextMenu : public UUserWidget
{
	GENERATED_BODY()

protected:

	virtual void NativeConstruct() override;

	//---------------------- Обработчики кликов ----------------------

private:

	UFUNCTION()
	void OnMainBtnClicked();
	
	UFUNCTION()
	void HandleBackgroundBtnClickedFromHUD();

	//---------------------- Вёрстка ----------------------

private:

	UPROPERTY(meta = (BindWidget))
	UButton* MainBtn;
};
