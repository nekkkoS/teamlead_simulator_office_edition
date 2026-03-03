// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WorkOnCurrentTaskWidget.generated.h"

class UActionFinishedWidget;
class UButton;
class UTextBlock;
/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UWorkOnCurrentTaskWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	explicit UWorkOnCurrentTaskWidget(const FObjectInitializer& ObjectInitializer);
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

private:
	UFUNCTION()
	void WorkOnCurrentTaskBtnClicked();

	UFUNCTION()
	void ThinkAgainBtnClicked();

	void BlurOffAndRemoveWidget();

	UFUNCTION()
	void HandleBackgroundBtnClickedFromHUD();

	UPROPERTY()
	TSubclassOf<UActionFinishedWidget> ActionFinishedWidgetClass;

	void ShowActionFinishedWidget() const;

private:
	UPROPERTY(meta = (BindWidget))
	UTextBlock* MainText;
	
	UPROPERTY(meta = (BindWidget))
	UButton* WorkOnCurrentTaskBtn;

	UPROPERTY(meta = (BindWidget))
	UButton* ThinkAgainBtn;
};
