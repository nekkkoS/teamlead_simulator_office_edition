// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "OpenTaskManagerForNextTaskWidget.generated.h"

class UButton;
class UTextBlock;
/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UOpenTaskManagerForNextTaskWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

private:
	UFUNCTION()
	void OpenTaskManagerBtnClicked();

	UFUNCTION()
	void ThinkAgainBtnClicked();

	void BlurOffAndRemoveWidget();

	UFUNCTION()
	void HandleBackgroundBtnClickedFromHUD();

private:
	UPROPERTY(meta = (BindWidget))
	UTextBlock* MainText;
	
	UPROPERTY(meta = (BindWidget))
	UButton* OpenTaskManagerBtn;

	UPROPERTY(meta = (BindWidget))
	UButton* ThinkAgainBtn;
};
