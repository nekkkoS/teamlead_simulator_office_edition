// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "EndOfGameWidget.generated.h"

enum class EGameOverReason : uint8;
class UButton;
class UTextBlock;
class UImage;
/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UEndOfGameWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

public:
	void SetDescriptionText(const FString& InText) const;
	void SetDaysBeforeDeadlineText(int32 DaysBeforeDeadline) const;
	void SetTasksCompletedText(int32 Completed, int32 Total) const;
	void SetTipText(const FString& InText) const;
	void SetShowTipText(const bool bVisible) const;
	void SetGifImage(EGameOverReason GameOverReason) const;

protected:
	UPROPERTY(EditDefaultsOnly, Category = "GIF")
	UMaterialInterface* HealthMaterial;

	UPROPERTY(EditDefaultsOnly, Category = "GIF")
	UMaterialInterface* BurnoutMaterial;

	UPROPERTY(EditDefaultsOnly, Category = "GIF")
	UMaterialInterface* CompanyStatusMaterial;

	UPROPERTY(EditDefaultsOnly, Category = "GIF")
	UMaterialInterface* DeadlineMaterial;

	UPROPERTY(EditDefaultsOnly, Category = "GIF")
	UMaterialInterface* WinMaterial;

	UFUNCTION()
	void OnReplayBtnClicked();
	
	//---------------------- Вёрстка ----------------------

private:
	UPROPERTY(meta = (BindWidget))
	UImage* GifImg;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* DescriptionText;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* DaysBeforeDeadlineText;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* TasksCompletedText;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* TipText;

	UPROPERTY(meta = (BindWidget))
	UButton* ReplayBtn;
};
