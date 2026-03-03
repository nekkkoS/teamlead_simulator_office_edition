// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "StartWidget.generated.h"

class UTeammateCardWidget;
class UVerticalBox;
class UButton;
class UTextBlock;
/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UStartWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

public:
	void Show();

protected:
	UPROPERTY(EditDefaultsOnly, Category = "TeammateCards")
	TArray<TSubclassOf<UTeammateCardWidget>> TeammateCardClasses;

	UPROPERTY()
	TArray<UTeammateCardWidget*> TeammateCards;

	UPROPERTY()
	TArray<UTeammateCardWidget*> SelectedTeammateCards;

private:
	UFUNCTION()
	void OnBuildTeamBtnClicked();

	UFUNCTION()
	void OnContinueBtnClicked();

	UFUNCTION()
	void OnStartSprintBtnClicked();

	UFUNCTION()
	void OnRandomTeammateSkillsBtnClicked();

	void SetupDeadlineAndBacklogText() const;

	void BlurOnAndBlockBackground() const;

	void BlurOffAndUnlockBackground() const;

	void CreateTeammateCards();

	UFUNCTION()
	void HandleCardClicked(UTeammateCardWidget* Card);

	void UpdateCardsAndContinueButton();

	void UpdateSelectedTeammatesCountText() const;
	
	
	//---------------------- Вёрстка ----------------------

private:
	UPROPERTY(meta = (BindWidget))
	UVerticalBox* FirstVertBox;

	UPROPERTY(meta = (BindWidget))
	UVerticalBox* SecondVertBox;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* SelectedTeammatesCountText;

	UPROPERTY(meta = (BindWidget))
	UVerticalBox* CardsVertBoxColumn1;

	UPROPERTY(meta = (BindWidget))
	UVerticalBox* CardsVertBoxColumn2;

	UPROPERTY(meta = (BindWidget))
	UVerticalBox* CardsVertBoxColumn3;

	UPROPERTY(meta = (BindWidget))
	UVerticalBox* CardsVertBoxColumn4;

	UPROPERTY(meta = (BindWidget))
	UVerticalBox* ThirdVertBox;
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* DaysBeforeDeadlineText;
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* InBackLogText;

protected:
	UPROPERTY(meta = (BindWidget), BlueprintReadOnly)
	UButton* BuildTeamBtn;

	UPROPERTY(meta = (BindWidget), BlueprintReadOnly)
	UButton* RandomTeammateSkillsBtn;
	
	UPROPERTY(meta = (BindWidget), BlueprintReadOnly)
	UButton* ContinueBtn;
	
	UPROPERTY(meta = (BindWidget), BlueprintReadOnly)
	UButton* StartSprintBtn;
};
