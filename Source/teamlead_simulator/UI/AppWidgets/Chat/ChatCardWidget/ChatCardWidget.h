// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ChatCardWidget.generated.h"

class UImage;
class UTextBlock;
/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UChatCardWidget : public UUserWidget
{
	GENERATED_BODY()

public:

	//------------ Layout ------------

	UPROPERTY(meta = (BindWidget))
	UImage* ChatPartnerAvatarImage;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* ChatPartnerNameText;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* MessageTimeText;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* MessageText;
};
