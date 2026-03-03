// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DaylykContextMenu.generated.h"

class UDaylykWidget;
class UButton;
class UTextBlock;
class UImage;
class UCanvasPanel;
/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UDaylykContextMenu : public UUserWidget
{
	GENERATED_BODY()

protected:
	explicit UDaylykContextMenu(const FObjectInitializer& ObjectInitializer);
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	
	//---------------------- Обработчики кликов ----------------------

private:

	UFUNCTION()
	void ConnectToDaylykBtnClicked();

	UFUNCTION()
	void HandleBackgroundBtnClickedFromHUD();

	
	//---------------------- Виджет дейлика ----------------------

private:

	void ShowDaylykWidget() const;

	UPROPERTY()
	TSubclassOf<UDaylykWidget> DaylykWidgetClass;

	
	//---------------------- Вёрстка ----------------------

	UPROPERTY(meta = (BindWidget))
	UButton* ConnectToDaylykBtn;
};
