// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "teamlead_simulator/UI/AppWidgets/AppWidgetBase/AppWidgetBase.h"
#include "InstructionWidget.generated.h"

class UScrollBox;

/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UInstructionWidget : public UAppWidgetBase
{
	GENERATED_BODY()

	UPROPERTY(meta = (BindWidget))
	UScrollBox* ContentScrollBox;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* InstructionText;
};
