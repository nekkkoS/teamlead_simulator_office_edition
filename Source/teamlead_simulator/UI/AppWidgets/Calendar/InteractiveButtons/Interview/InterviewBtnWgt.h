// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "InterviewBtnWgt.generated.h"

class UTeammateManager;
class UTimeManager;
class UTextBlock;
class UButton;
/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UInterviewBtnWgt : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

private:

	UPROPERTY()
	UTimeManager* TimeManager;

	UFUNCTION()
	void OnDayOfWeekChanged();

	UPROPERTY()
	TArray<FString> CandidateNames;

	void UpdateInterviewName();

public:

	UPROPERTY(meta = (BindWidget))
	UButton* MainBtn;

private:

	UPROPERTY(meta = (BindWidget))
	UTextBlock* EventNameText;
};
