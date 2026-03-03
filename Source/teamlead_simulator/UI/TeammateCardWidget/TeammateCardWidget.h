// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "teamlead_simulator/Core/Teammate/Teammate.h"
#include "TeammateCardWidget.generated.h"

class UTextBlock;
class UImage;
class UButton;
/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UTeammateCardWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable)
	const FTeammateInitData& GetTeammateInfo() const { return TeammateInfo; }
	void SetNewSkills(const FTeammateInitData& NewData);

	void SetSelected(bool InSelected);
	void SetCardEnabled(bool IsEnabled);

	UFUNCTION(BlueprintCallable)
	bool GetIsSelected() const { return IsSelected; }
	
	DECLARE_MULTICAST_DELEGATE_OneParam(FOnCardClicked, UTeammateCardWidget*);
	FOnCardClicked OnCardClicked;

	static void GetAllProgrammerSkills(TArray<EProgrammerSkillName>& OutSkills);
	static void AssignRandomSkills(FTeammateInitData& TeammateData, int32 SkillsCount = 3);
	void SetSkillsText() const;

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	
	UPROPERTY(EditDefaultsOnly, Category = "TeammateInfo")
	FTeammateInitData TeammateInfo;

private:
	void SetAvatarImg() const;

	UFUNCTION()
	void OnMainBtnClicked();

	bool IsSelected = false;

protected:
	UPROPERTY(meta = (BindWidget), BlueprintReadOnly)
	UButton* MainBtn;

private:
	UPROPERTY(meta = (BindWidget))
	UImage* ProgrammerAvatarImg;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* ProgrammerNameText;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* ProgrammerSkillsText;
};
