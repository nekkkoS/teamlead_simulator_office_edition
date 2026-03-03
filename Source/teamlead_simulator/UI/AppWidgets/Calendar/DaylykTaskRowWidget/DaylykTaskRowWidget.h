// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DaylykTaskRowWidget.generated.h"

class UTask;
class UTextBlock;
class UButton;
class UCanvasPanel;
/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UDaylykTaskRowWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void SetTaskNameText(const UTask* Task) const;

	UPROPERTY(meta = (BindWidget))
	UButton* MainBtn;

private:
	UPROPERTY(meta = (BindWidget))
	UTextBlock* TaskNameText;
};
