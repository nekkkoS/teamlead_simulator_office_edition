// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TeamLeadStatsWidget.generated.h"

class UCanvasPanel;
class UImage;
class UTextBlock;
class UTeamLeadSubsystem;
/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UTeamLeadStatsWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

private:

	// Обновление UI при изменении статов
	UFUNCTION()
	void UpdateStats();

	UPROPERTY()
	UTeamLeadSubsystem* StatsSubsystem;

	FSlateColor GetColorForValue(float Value, const bool bInvert = false) const;

private:

	//------------ Layout ------------

	UPROPERTY(meta = (BindWidget))
	UTextBlock* HealthText;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* HealthStatusText;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* BurnoutText;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* BurnoutStatusText;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* CompanyStatusText;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* CompanyStatusStatusText;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* ProductivityText;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* ProductivityStatusText;
};
