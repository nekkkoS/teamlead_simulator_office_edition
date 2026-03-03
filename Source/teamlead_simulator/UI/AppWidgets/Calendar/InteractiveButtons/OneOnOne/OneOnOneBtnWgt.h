// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "OneOnOneBtnWgt.generated.h"

class UStartGameManager;
class UTeammateManager;
class UTimeManager;
class UTextBlock;
class UButton;
/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UOneOnOneBtnWgt : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

private:

	UPROPERTY()
	UTimeManager* TimeManager;

	UPROPERTY()
	UTeammateManager* TeammateManager;

	UFUNCTION()
	void OnDayOfWeekChanged();

	UFUNCTION()
	void UpdateEventNameText();

public:

	UPROPERTY(meta = (BindWidget))
	UButton* MainBtn;

private:

	UPROPERTY(meta = (BindWidget))
	UTextBlock* EventNameText;
};
