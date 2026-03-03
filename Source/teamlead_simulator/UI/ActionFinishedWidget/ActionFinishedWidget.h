// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ActionFinishedWidget.generated.h"

class UBorder;
class UTextBlock;
class UButton;
/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UActionFinishedWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void SetActionFinishedText(const FText& NewText) const;
	void SetOuterBorderColorYellow() const;
	void SetOuterBorderColorRed() const;
	void SetOuterBorderColorGreen() const;

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	UFUNCTION()
	void OnBackGroundBtnClicked();

	UPROPERTY(meta = (BindWidget))
	UButton* BackGroundBtn;

	UPROPERTY(meta = (BindWidget))
	UBorder* OuterBorder;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* ActionFinishedText;
};
