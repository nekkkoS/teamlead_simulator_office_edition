// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "LunchBtnWgt.generated.h"

class UActionFinishedWidget;
class UTextBlock;
class UButton;
/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API ULunchBtnWgt : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(meta = (BindWidget))
	UButton* MainBtn;
};
