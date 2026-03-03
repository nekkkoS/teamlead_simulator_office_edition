// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "KnowledgeSharingBtnWgt.generated.h"

class UTextBlock;
class UButton;
/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UKnowledgeSharingBtnWgt : public UUserWidget
{
	GENERATED_BODY()

public:

	UPROPERTY(meta = (BindWidget))
	UButton* MainBtn;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* EventNameText;
};
