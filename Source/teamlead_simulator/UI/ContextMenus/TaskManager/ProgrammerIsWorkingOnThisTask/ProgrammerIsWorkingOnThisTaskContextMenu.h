// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ProgrammerIsWorkingOnThisTaskContextMenu.generated.h"

class UTLSimHUDWidget;
class UTextBlock;
class UButton;
class UImage;
class UCanvasPanel;
/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UProgrammerIsWorkingOnThisTaskContextMenu : public UUserWidget
{
	GENERATED_BODY()

public:
	void SetResponsibleProgrammerName(const FString& ResponsibleProgrammerNameIn);

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

private:
	UTLSimHUDWidget* GetHUDWidget() const;

	UFUNCTION()
	void MainBtnClicked();

	UFUNCTION()
	void HandleBackgroundBtnClickedFromHUD();

	FString ResponsibleProgrammerName = "";

	
	//---------------------- Вёрстка ----------------------

private:
	UPROPERTY(meta = (BindWidget))
	UButton* MainBtn;
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* DescriptionText;
};
