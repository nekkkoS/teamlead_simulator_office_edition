// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TableWidget.generated.h"

class UTask;
class UTaskManager;
class UTimeManager;
class URowWidget;
class UTableHeaderWidget;
class UScrollBox;
class UImage;
class UCanvasPanel;

/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UTableWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION()
	void UpdateTable();

protected:
	explicit UTableWidget(const FObjectInitializer& ObjectInitializer);
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

private:
	UFUNCTION()
	void OnTimeChanged();

	UPROPERTY()
	UTimeManager* TimeManager;

	UPROPERTY()
	UTaskManager* TaskManager;

	UPROPERTY()
	TSubclassOf<URowWidget> RowWidgetClass;

	UPROPERTY()
	TArray<URowWidget*> RowWidgets;

	FString BuildEstimatedHoursString(UTask* Task) const;

	
	//---------------------- Вёрстка ----------------------

private:
	UPROPERTY(meta = (BindWidget))
	UImage* ShadowImage;

	UPROPERTY(meta = (BindWidget))
	UScrollBox* MainScrollBox;
};
