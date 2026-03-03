// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MainPartOfTheTaskIsReadyWidget.generated.h"

class UActionFinishedWidget;
class USizeBox;
class UVerticalBox;
class UButton;
/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UMainPartOfTheTaskIsReadyWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	explicit UMainPartOfTheTaskIsReadyWidget(const FObjectInitializer& ObjectInitializer);
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

private:
	UFUNCTION()
	void SendToQABtnClicked();

	UFUNCTION()
	void WriteTestsBtnClicked();

	UFUNCTION()
	void WriteQAInstructionsBtnClicked();

	UFUNCTION()
	void ThinkAgainBtnClicked();

	UFUNCTION()
	void HandleBackgroundBtnClickedFromHUD();

	void BlurOffAndRemoveWidget();

	UPROPERTY()
	TSubclassOf<UActionFinishedWidget> ActionFinishedWidgetClass;

	void ShowActionFinishedWidgetSendToQA() const;
	void ShowActionFinishedWidgetWriteTests() const;
	void ShowActionFinishedWidgetWriteQAInstructions() const;

private:
	UPROPERTY(meta = (BindWidget))
	UVerticalBox* BtnsVerticalBox;
	
	UPROPERTY(meta = (BindWidget))
	UButton* SendToQABtn;

	UPROPERTY(meta = (BindWidget))
	USizeBox* WriteTestsSizeBox;
	
	UPROPERTY(meta = (BindWidget))
	UButton* WriteTestsBtn;

	UPROPERTY(meta = (BindWidget))
	USizeBox* WriteQAInstructionsSizeBox;

	UPROPERTY(meta = (BindWidget))
	UButton* WriteQAInstructionsBtn;

	UPROPERTY(meta = (BindWidget))
	UButton* ThinkAgainBtn;
};
