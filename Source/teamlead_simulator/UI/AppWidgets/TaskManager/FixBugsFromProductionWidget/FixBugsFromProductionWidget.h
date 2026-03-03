// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "FixBugsFromProductionWidget.generated.h"

class UActionFinishedWidget;
class UButton;
class UInboxCardWidget;
class UTask;
/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UFixBugsFromProductionWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void Init(UTask* Task);

protected:
	explicit UFixBugsFromProductionWidget(const FObjectInitializer& ObjectInitializer);
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

private:

	UPROPERTY()
	UTask* TaskForThisWidget = nullptr;

	UPROPERTY()
	UInboxCardWidget* OwnerWidget = nullptr;

	UFUNCTION()
	void FixBugBtnClicked();

	UFUNCTION()
	void HandleBackgroundBtnClickedFromHUD();

	UPROPERTY()
	TSubclassOf<UActionFinishedWidget> ActionFinishedWidgetClass;

	void ShowActionFinishedWidget() const;

	
	//---------------------- Вёрстка ----------------------
	
protected:
	UPROPERTY(meta = (BindWidget), BlueprintReadOnly)
	UButton* FixBugsBtn;
};
