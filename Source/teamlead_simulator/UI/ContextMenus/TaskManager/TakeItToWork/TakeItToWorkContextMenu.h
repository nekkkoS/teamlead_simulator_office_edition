// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TakeItToWorkContextMenu.generated.h"

class UTLSimHUDWidget;
class UTask;
class UTextBlock;
class UButton;
class UImage;
class UCanvasPanel;
/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UTakeItToWorkContextMenu : public UUserWidget
{
	GENERATED_BODY()

public:
	void SetTask(UTask* Task);

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

private:
	UTLSimHUDWidget* GetHUDWidget() const;

	UFUNCTION()
	void MainBtnClicked();

	UFUNCTION()
	void HandleBackgroundBtnClickedFromHUD();

	UPROPERTY()
	UTask* TaskForThisWidget = nullptr;

	
	//---------------------- Вёрстка ----------------------

private:

	UPROPERTY(meta = (BindWidget))
	UButton* MainBtn;
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* DescriptionText;
};
