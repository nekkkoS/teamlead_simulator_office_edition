// Fill out your copyright notice in the Description page of Project Settings.


#include "TeammateCardWidget.h"

#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"

void UTeammateCardWidget::SetNewSkills(const FTeammateInitData& NewData)
{
	TeammateInfo = NewData;
}

void UTeammateCardWidget::SetSelected(bool InSelected)
{
	IsSelected = InSelected;
}

void UTeammateCardWidget::SetCardEnabled(bool IsEnabled)
{
	if (MainBtn)
		MainBtn->SetIsEnabled(IsEnabled);
}

void UTeammateCardWidget::GetAllProgrammerSkills(TArray<EProgrammerSkillName>& OutSkills)
{
	OutSkills.Empty();

	const UEnum* EnumPtr = StaticEnum<EProgrammerSkillName>();
	if (!EnumPtr)
		return;
	
	const int32 EnumCount = EnumPtr->NumEnums() - 1;
	for (int32 i = 0; i < EnumCount; ++i)
	{
		EProgrammerSkillName Skill = static_cast<EProgrammerSkillName>(EnumPtr->GetValueByIndex(i));
		OutSkills.Add(Skill);
	}
}

void UTeammateCardWidget::AssignRandomSkills(FTeammateInitData& TeammateData, int32 SkillsCount)
{
	TArray<EProgrammerSkillName> AllSkills;
	GetAllProgrammerSkills(AllSkills);
	
	if (AllSkills.Num() < SkillsCount)
	{
		UE_LOG(LogTemp, Warning, TEXT("Not enough skills to assign"));
		return;
	}

	TeammateData.Skills.Empty();

	for (int32 i = 0; i < SkillsCount; ++i)
	{
		const int32 RandIndex = FMath::RandRange(0, AllSkills.Num() - 1);
		TeammateData.Skills.Add(AllSkills[RandIndex]);
		AllSkills.RemoveAtSwap(RandIndex); // гарантирует уникальность
	}
}

void UTeammateCardWidget::SetSkillsText() const
{
	TArray<FString> SkillStrings;
	for (const EProgrammerSkillName& Skill : TeammateInfo.Skills)
	{
		FString SkillNameStr = StaticEnum<EProgrammerSkillName>()->
			GetDisplayNameTextByValue(static_cast<int64>(Skill)).ToString();
		SkillStrings.Add(FString::Printf(TEXT("%s"), *SkillNameStr));
	}

	const FString JoinedSkills = FString::Join(SkillStrings, TEXT(", "));
	ProgrammerSkillsText->SetText(FText::FromString(JoinedSkills));
}

void UTeammateCardWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	ProgrammerNameText->SetText(FText::FromString(TeammateInfo.Name));
	AssignRandomSkills(TeammateInfo);
	SetSkillsText();

	if (MainBtn)
		MainBtn->OnClicked.AddDynamic(this, &UTeammateCardWidget::OnMainBtnClicked);
}

void UTeammateCardWidget::NativeDestruct()
{
	if (MainBtn)
		MainBtn->OnClicked.RemoveDynamic(this, &UTeammateCardWidget::OnMainBtnClicked);
	
	Super::NativeDestruct();
}

void UTeammateCardWidget::SetAvatarImg() const
{
	if (!TeammateInfo.Avatar)
		return;
	
	FSlateBrush Brush;
	Brush.SetResourceObject(TeammateInfo.Avatar);
	ProgrammerAvatarImg->SetBrush(Brush);
}

void UTeammateCardWidget::OnMainBtnClicked()
{
	OnCardClicked.Broadcast(this);
}
