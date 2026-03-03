// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TimeWidget.generated.h"

class UCanvasPanel;
class UImage;
class UTextBlock;
/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UTimeWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;
	
	void UpdateTime(const class UTimeManager* TimeManager) const;

private:

	UFUNCTION()
	void OnTimeChanged();

private:

	//------------ Layout ------------

	UPROPERTY(meta = (BindWidget))
	UTextBlock* GameDayAndDayOfWeekText;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* TimeText;
};
