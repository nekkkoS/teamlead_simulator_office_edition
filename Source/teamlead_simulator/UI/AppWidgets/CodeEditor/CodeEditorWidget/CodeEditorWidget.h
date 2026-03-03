// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "teamlead_simulator/UI/AppWidgets/AppWidgetBase/AppWidgetBase.h"
#include "CodeEditorWidget.generated.h"

class UMainPartOfTheTaskIsReadyWidget;
class UOpenTaskManagerForNextTaskWidget;
class UWorkOnCurrentTaskWidget;
/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UCodeEditorWidget : public UAppWidgetBase
{
	GENERATED_BODY()

protected:
	explicit UCodeEditorWidget(const FObjectInitializer& ObjectInitializer);
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

private:
	UFUNCTION()
	void WorkButtonClicked();
	void ShowWorkOnCurrentTaskWidget() const;
	void ShowOpenTaskManagerForNextTaskWidget() const;
	void ShowMainPartOfTheTaskIsReadyWidget() const;

	UPROPERTY()
	TSubclassOf<UWorkOnCurrentTaskWidget> WorkOnCurrentTaskWidgetClass;

	UPROPERTY()
	TSubclassOf<UOpenTaskManagerForNextTaskWidget> OpenTaskManagerForNextTaskWidgetClass;

	UPROPERTY()
	TSubclassOf<UMainPartOfTheTaskIsReadyWidget> MainPartOfTheTaskIsReadyWidgetClass;

	UFUNCTION()
	void OnTimeChanged();
	void ChangeWorkBtnImage();

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TArray<UTexture2D*> WorkBtnImages;

	UPROPERTY(BlueprintReadOnly)
	int32 CurrentIndex = INDEX_NONE;
	
	UPROPERTY(meta = (BindWidget), BlueprintReadOnly)
	UButton* WorkBtn;

	UPROPERTY(meta = (BindWidget))
	UImage* WorkBtnImg;
};
