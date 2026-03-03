// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "teamlead_simulator/UI/AppWidgets/AppWidgetBase/AppWidgetBase.h"
#include "TaskManagerWidget.generated.h"

class UTextBlock;
class UInboxWidget;
class UTableWidget;

/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UTaskManagerWidget : public UAppWidgetBase
{
	GENERATED_BODY()

public:

	UTableWidget* GetTasksSectionWidget() const { return TasksSectionWidget; }

private:

	UPROPERTY(meta = (BindWidget))
	UTextBlock* InboxSectionTitleText;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* TasksSectionTitleText;

	UPROPERTY(meta = (BindWidget))
	UInboxWidget* InboxSectionWidget;

	UPROPERTY(meta = (BindWidget))
	UTableWidget* TasksSectionWidget;
	
};
