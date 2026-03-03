// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "HabrContextMenu.generated.h"


class UButton;
class UImage;
class UTextBlock;
/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UHabrContextMenu : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	//---------------------- Обработчики кликов ----------------------

private:

	UFUNCTION()
	void ReadHabrBtnClicked();

	UFUNCTION()
	void HandleBackgroundBtnClickedFromHUD();
	

	//---------------------- Вёрстка ----------------------

private:

	UPROPERTY(meta = (BindWidget))
	UButton* ReadHabrBtn;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* ReadHabrText;
};
