// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "AppWidgetBase.generated.h"

class UCanvasPanel;
class UImage;
class UButton;
class UTextBlock;
/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UAppWidgetBase : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeOnInitialized() override;

	UFUNCTION()
	void OnCloseButtonClicked();

	UPROPERTY(meta = (BindWidget))
	UImage* ShadowImage;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* WindowNameText;

	UPROPERTY(meta = (BindWidget), BlueprintReadOnly)
	UButton* CloseBtn;
};
