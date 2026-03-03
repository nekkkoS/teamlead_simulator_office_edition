// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "teamlead_simulator/UI/AppWidgets/AppWidgetBase/AppWidgetBase.h"
#include "BrowserWidget.generated.h"

class UYouTubeContextMenu;
class UHabrContextMenu;
/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UBrowserWidget : public UAppWidgetBase
{
	GENERATED_BODY()

protected:
	explicit UBrowserWidget(const FObjectInitializer& ObjectInitializer);
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

private:

	UFUNCTION()
	void OnHabrButtonClicked();

	UFUNCTION()
	void OnYouTubeButtonClicked();

	//---------------------- Вёрстка ----------------------

	UPROPERTY(meta = (BindWidget))
	UButton* HabrButton;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* HabrText;

	UPROPERTY(meta = (BindWidget))
	UButton* YouTubeButton;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* YouTubeText;

	//---------------------- ___ ----------------------

	UPROPERTY()
	TSubclassOf<UHabrContextMenu> HabrContextMenuClass;

	UPROPERTY()
	TSubclassOf<UYouTubeContextMenu> YouTubeContextMenuClass;
};
